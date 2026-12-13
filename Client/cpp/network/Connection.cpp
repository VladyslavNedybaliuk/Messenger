#include "Connection.hpp"

#include <QCoreApplication>
#include <QDebug>
#include <QCryptographicHash>
#include <QFile>
#include <QSslCertificate>
#include <QSslConfiguration>
#include <QSslError>

Connection::Connection(QObject *parent)
    : QObject(parent)
    , _socket(new QSslSocket(this))
{
    configureTls();
    connect(_socket, &QSslSocket::encrypted, this, &Connection::connected);
    connect(_socket,
            &QSslSocket::sslErrors,
            this,
            [](const QList<QSslError> &errs) {
                for (const QSslError &e : errs)
                    qWarning() << "TLS error:" << e.errorString() << "server certificate sha1:"
                               << e.certificate().digest(QCryptographicHash::Sha1).toHex(':');
            });
    connect(_socket, &QTcpSocket::readyRead, this, &Connection::onReadyRead);
    connect(_socket, &QTcpSocket::disconnected, this, &Connection::disconnected);
    connect(_socket, &QTcpSocket::errorOccurred, this, [this] { onSocketError(); });
}

void Connection::configureTls()
{
    QSslConfiguration config = QSslConfiguration::defaultConfiguration();
    config.setProtocol(QSsl::TlsV1_2OrLater);

    const QStringList candidates{qEnvironmentVariable("MESSENGER_CA"),
                                 QCoreApplication::applicationDirPath() + "/server.crt",
                                 QStringLiteral("server.crt"),
                                 QStringLiteral(":/certs/server.crt")};
    for (const QString &path : candidates) {
        if (path.isEmpty() || !QFile::exists(path))
            continue;
        const QList<QSslCertificate> certs = QSslCertificate::fromPath(path);
        if (!certs.isEmpty()) {
            config.addCaCertificates(certs);
            qInfo() << "TLS: trusted server certificate loaded from" << path << "sha1:"
                    << certs.first().digest(QCryptographicHash::Sha1).toHex(':');
            break;
        }
    }
    _socket->setSslConfiguration(config);

    if (qEnvironmentVariableIntValue("MESSENGER_TLS_INSECURE") == 1) {
        qWarning() << "TLS: certificate verification is DISABLED (MESSENGER_TLS_INSECURE=1)";
        connect(_socket, &QSslSocket::sslErrors, _socket, [this] { _socket->ignoreSslErrors(); });
    }
}

void Connection::onSocketError()
{
    if (_socket->state() == QAbstractSocket::UnconnectedState)
        emit disconnected();
}

void Connection::connectToServer(const QString &host, quint16 port)
{
    _socket->abort();
    _socket->connectToHostEncrypted(host, port);
}

void Connection::disconnectFromServer()
{
    _socket->disconnectFromHost();
}

void Connection::sendPacket(MessageType type, const QByteArray &payload)
{
    if (_socket->state() != QAbstractSocket::ConnectedState || !_socket->isEncrypted())
        return;

    _socket->write(MessageHelper::serialize(type, payload));
}

void Connection::onReadyRead()
{
    _buffer.append(_socket->readAll());

    while (true) {
        MessageType type;
        QByteArray payload;

        const DeserializeResult res = MessageHelper::deserialize(_buffer, type, payload);

        if (res == DeserializeResult::Ok) {
            emit packetReceived(type, payload);
        } else if (res == DeserializeResult::NeedMoreData) {
            break;
        } else {
            qWarning() << "Protocol violation, disconnecting";
            _socket->abort();
            emit protocolError();
            break;
        }
    }
}
