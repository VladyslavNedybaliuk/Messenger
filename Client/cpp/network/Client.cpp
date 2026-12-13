#include "Client.hpp"

Client::Client(HandlerRegistry &registry, QObject *parent)
    : QObject(parent)
    , _connection(new Connection(this))
    , _registry(registry)
    , _reconnectTimer(new QTimer(this))
{
    _reconnectTimer->setSingleShot(true);
    connect(_reconnectTimer, &QTimer::timeout, this, [this] {
        _connection->connectToServer(_host, _port);
    });
    connect(_connection, &Connection::connected, this, &Client::onConnected);
    connect(_connection, &Connection::disconnected, this, &Client::onDisconnected);
    connect(_connection, &Connection::packetReceived, this, &Client::handleMessage);
}

void Client::onConnected()
{
    _backoffMs = kMinReconnectMs;
    emit connected();
}

void Client::onDisconnected()
{
    emit disconnected();
    if (_reconnectTimer->isActive() || _host.isEmpty())
        return;
    _reconnectTimer->start(_backoffMs);
    _backoffMs = qMin(_backoffMs * 2, kMaxReconnectMs);
}

void Client::handleMessage(MessageType type, const QByteArray &payload)
{
    auto handler = _registry.get(type);

    if (!handler) {
        qWarning() << "No handler for type:" << static_cast<int>(type);
        return;
    }

    handler->handle(payload);
}

void Client::connectToServer(const QString &host, quint16 port)
{
    _host = host;
    _port = port;
    _connection->connectToServer(host, port);
}

void Client::sendMessage(MessageType type, const QByteArray &payload)
{
    _connection->sendPacket(type, payload);
}
