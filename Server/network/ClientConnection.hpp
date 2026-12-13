#pragma once

#include "MessageTypes.hpp"

#include <QByteArray>
#include <QObject>
#include <QTcpSocket>

class ClientConnection : public QObject
{
    Q_OBJECT
public:
    explicit ClientConnection(QTcpSocket *socket, QObject *parent = nullptr);

    void sendPacket(MessageType type, const QByteArray &payload);
    void disconnectFromHost();
    void abort();

signals:
    void packetReceived(MessageType type, const QByteArray &payload);
    void protocolError();
    void disconnected();

private slots:
    void onReadyRead();

private:
    QTcpSocket *_socket;
    QByteArray _buffer;
};
