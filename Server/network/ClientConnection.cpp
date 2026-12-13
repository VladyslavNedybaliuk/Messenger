#include "ClientConnection.hpp"
#include "MessageHelper.hpp"

ClientConnection::ClientConnection(QTcpSocket *socket, QObject *parent)
    : QObject(parent)
    , _socket(socket)
{
    _socket->setParent(this);
    connect(_socket, &QTcpSocket::readyRead, this, &ClientConnection::onReadyRead);
    connect(_socket, &QTcpSocket::disconnected, this, &ClientConnection::disconnected);

    if (_socket->bytesAvailable() > 0)
        QMetaObject::invokeMethod(this, &ClientConnection::onReadyRead, Qt::QueuedConnection);
}

void ClientConnection::sendPacket(MessageType type, const QByteArray &payload)
{
    if (_socket->state() != QAbstractSocket::ConnectedState)
        return;
    _socket->write(MessageHelper::serialize(type, payload));
}

void ClientConnection::onReadyRead()
{
    _buffer.append(_socket->readAll());

    while (_socket->state() == QAbstractSocket::ConnectedState) {
        MessageType type;
        QByteArray payload;

        switch (MessageHelper::deserialize(_buffer, type, payload)) {
        case DeserializeResult::Ok:
            emit packetReceived(type, payload);
            continue;
        case DeserializeResult::NeedMoreData:
            return;
        case DeserializeResult::ProtocolError:
            _socket->abort();
            emit protocolError();
            return;
        }
    }
}

void ClientConnection::disconnectFromHost()
{
    _socket->disconnectFromHost();
}
void ClientConnection::abort()
{
    _socket->abort();
}
