#include "Server.hpp"
#include "../handlers/ResponseBuilder.hpp"
#include "MessageTypes.hpp"
#include "PresenceEntry.hpp"

#include <QDebug>
#include <QFile>
#include <QSslCertificate>
#include <QSslConfiguration>
#include <QSslKey>
#include <QSslSocket>
#include <QTimer>

Server::Server(HandlerRegistry &handlerRegistry,
               UserService *userService,
               ChatService *chatService,
               QObject *parent)
    : QSslServer(parent)
    , _registry(handlerRegistry)
    , _userService(userService)
    , _chatService(chatService)
{
    connect(this, &QTcpServer::pendingConnectionAvailable, this, &Server::onNewConnection);
    connect(this, &QSslServer::errorOccurred, this, [](QSslSocket *, QAbstractSocket::SocketError e) {
        qWarning() << "TLS: connection error" << e;
    });
    setMaxPendingConnections(256);
    auto *acceptWatchdog = new QTimer(this);
    acceptWatchdog->setInterval(1000);
    connect(acceptWatchdog, &QTimer::timeout, this, [this] {
        if (isListening())
            resumeAccepting();
    });
    acceptWatchdog->start();
    connect(this, &QSslServer::sslErrors, this, [](QSslSocket *, const QList<QSslError> &errs) {
        for (const QSslError &er : errs)
            qWarning() << "TLS: handshake error:" << er.errorString();
    });
}

bool Server::loadTlsConfiguration()
{
    const QString certPath = qEnvironmentVariable("MESSENGER_TLS_CERT", "server.crt");
    const QString keyPath = qEnvironmentVariable("MESSENGER_TLS_KEY", "server.key");

    QFile certFile(certPath);
    QFile keyFile(keyPath);
    if (!certFile.open(QIODevice::ReadOnly) || !keyFile.open(QIODevice::ReadOnly)) {
        qCritical() << "TLS: cannot read certificate/key:" << certPath << keyPath
                    << "- generate them with scripts/gen-cert";
        return false;
    }

    const QSslCertificate cert(&certFile, QSsl::Pem);
    const QSslKey key(&keyFile, QSsl::Rsa, QSsl::Pem);
    if (cert.isNull() || key.isNull()) {
        qCritical() << "TLS: certificate or RSA private key is invalid";
        return false;
    }

    QSslConfiguration config = QSslConfiguration::defaultConfiguration();
    config.setLocalCertificate(cert);
    config.setPrivateKey(key);
    config.setProtocol(qEnvironmentVariableIntValue("MESSENGER_TLS13") == 1 ? QSsl::TlsV1_2OrLater
                                                                            : QSsl::TlsV1_2);
    config.setPeerVerifyMode(QSslSocket::VerifyNone);
    setSslConfiguration(config);
    setHandshakeTimeout(5000);
    return true;
}

bool Server::startServer(quint16 port)
{
    if (!QSslSocket::supportsSsl()) {
        qCritical() << "TLS is not available in this Qt build";
        return false;
    }
    if (!loadTlsConfiguration())
        return false;

    if (!listen(QHostAddress::Any, port)) {
        qDebug() << "Server failed to start!";
        return false;
    }

    qDebug() << "Server started on port" << port;
    return true;
}

void Server::onNewConnection()
{
    QTcpSocket *socket = nextPendingConnection();
    if (!socket)
        return;

    auto *session = new ClientSession(socket, _registry, this);
    connect(session, &ClientSession::pushRequested, this, &Server::onPush);
    connect(session, &ClientSession::authenticated, this, &Server::onSessionAuthenticated);
    connect(session, &ClientSession::disconnected, this, &Server::onSessionDisconnected);
    connect(session, &ClientSession::loggedOut, this, &Server::onSessionLoggedOut);
    connect(session, &ClientSession::presenceRequested, this, &Server::onSessionPresenceRequested);

    qDebug() << "Client connected (TLS):" << socket->peerAddress().toString();
    sessions.push_front(session);
}

void Server::onPush(int userId, const Response &response)
{
    for (ClientSession *s : std::as_const(sessions)) {
        if (s->userId() == userId)
            s->sendMessage(response.type, response.payload);
    }
}

void Server::onSessionAuthenticated(ClientSession *session)
{
    const int userId = session->userId();
    const QList<PresenceEntry> entries = presenceEntries(_chatService->peerIdsOf(userId));

    const Response snapshot = ResponseBuilder::makeResponse(MessageType::User,
                                                            Action::PresenceSnapshot,
                                                            entries);
    session->sendMessage(snapshot.type, snapshot.payload);

    int count = 0;
    for (ClientSession *s : std::as_const(sessions))
        if (s->userId() == userId)
            ++count;

    if (count == 1)
        notifyPresence(userId, true, 0);
}

QList<PresenceEntry> Server::presenceEntries(const QList<int> &userIds) const
{
    const QHash<int, qint64> lastSeen = _userService->lastSeenByIds(userIds);

    QList<PresenceEntry> entries;
    entries.reserve(userIds.size());
    for (int id : userIds) {
        PresenceEntry e;
        e.userId = id;
        e.online = isOnline(id);
        e.lastSeen = e.online ? 0 : lastSeen.value(id, 0);
        entries.append(e);
    }
    return entries;
}

void Server::onSessionPresenceRequested(ClientSession *session, const QList<int> &userIds)
{
    const Response response = ResponseBuilder::makeResponse(MessageType::User,
                                                            Action::PresenceInfo,
                                                            presenceEntries(userIds));
    session->sendMessage(response.type, response.payload);
}

bool Server::isOnline(int userId) const
{
    for (ClientSession *s : std::as_const(sessions))
        if (s->userId() == userId)
            return true;
    return false;
}

void Server::notifyPresence(int userId, bool online, qint64 lastSeen)
{
    const QList<int> peers = _chatService->peerIdsOf(userId);
    for (ClientSession *s : sessions)
        if (peers.contains(s->userId())) {
            Response r = ResponseBuilder::makeResponse(MessageType::User,
                                                       Action::PresenceChanged,
                                                       userId,
                                                       online,
                                                       lastSeen);

            s->sendMessage(r.type, r.payload);
        }
}

void Server::onSessionDisconnected(ClientSession *session)
{
    const int userId = session->userId();

    sessions.removeOne(session);
    session->deleteLater();

    if (userId >= 0)
        markOfflineIfLast(userId);
}

void Server::onSessionLoggedOut(ClientSession *, int userId)
{
    markOfflineIfLast(userId);
}

void Server::markOfflineIfLast(int userId)
{
    if (isOnline(userId))
        return;

    const qint64 now = QDateTime::currentSecsSinceEpoch();
    _userService->updateLastSeen(userId, now);
    notifyPresence(userId, false, now);
}
