#include <QDebug>

#include "ClientSession.hpp"

ClientSession::ClientSession(QTcpSocket *socket, HandlerRegistry &handlerRegistry, QObject *parent)
    : QObject(parent)
    , _clientConnection(new ClientConnection(socket, this))
    , _registry(handlerRegistry)
{
    connect(_clientConnection, &ClientConnection::packetReceived, this, &ClientSession::onMessage);
    connect(_clientConnection, &ClientConnection::disconnected, this, [this] {
        emit disconnected(this);
    });
}

void ClientSession::onMessage(MessageType type, const QByteArray &payload)
{
    HandlerResult result = handleMessage(type, payload);

    if (result.authenticatedUserId != -1) {
        _userId = result.authenticatedUserId;
        emit authenticated(this);
    }

    if (result.loggedOut && _userId != -1) {
        const int previousUserId = _userId;
        _userId = -1;
        emit loggedOut(this, previousUserId);
    }

    if (!result.presenceRequest.isEmpty())
        emit presenceRequested(this, result.presenceRequest);

    for (const auto &r : result.responses)
        _clientConnection->sendPacket(r.type, r.payload);

    for (const PushMessage &p : result.pushes)
        emit pushRequested(p.userId, p.response);

    if (result.closeConnection)
        _clientConnection->disconnectFromHost();
}

HandlerResult ClientSession::handleMessage(MessageType type, const QByteArray &payload)
{
    IHandler *handler = _registry.get(type);

    if (!handler) {
        qWarning() << "No handler for type:" << static_cast<int>(type);
        return {};
    }

    if (handler->requiresAuth() && _userId == -1) {
        HandlerResult result;
        result.responses.push_back({MessageType::Auth, "Not authenticated"});
        result.closeConnection = true;
        return result;
    }

    return handler->handle(payload, _userId);
}

void ClientSession::sendMessage(MessageType type, const QByteArray &payload)
{
    _clientConnection->sendPacket(type, payload);
}
