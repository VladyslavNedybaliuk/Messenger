#pragma once

#include "MessageHelper.hpp"

#include <QByteArray>
#include <QObject>
#include <QSslSocket>

class Connection : public QObject
{
    Q_OBJECT
public:
    explicit Connection(QObject *parent = nullptr);

    void connectToServer(const QString &host, quint16 port);
    void disconnectFromServer();
    void sendPacket(MessageType type, const QByteArray &payload);

signals:
    void connected();
    void disconnected();
    void packetReceived(MessageType type, const QByteArray &payload);
    void protocolError();

private slots:
    void onReadyRead();

private:
    void onSocketError();
    void configureTls();

private:
    QSslSocket *_socket;
    QByteArray _buffer;
};
