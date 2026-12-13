#pragma once

#include "../handlers/HandlerRegistry.hpp"
#include "Connection.hpp"

#include <QTimer>

class Client : public QObject
{
    Q_OBJECT
public:
    explicit Client(HandlerRegistry &registry, QObject *parent = nullptr);

    void connectToServer(const QString &host, quint16 port);
    void sendMessage(MessageType type, const QByteArray &payload);

signals:
    void connected();
    void disconnected();

private:
    void handleMessage(MessageType type, const QByteArray &payload);
    void onConnected();
    void onDisconnected();

private:
    static constexpr int kMinReconnectMs = 1000;
    static constexpr int kMaxReconnectMs = 15000;

    Connection *_connection;
    HandlerRegistry &_registry;
    QTimer *_reconnectTimer;
    QString _host;
    quint16 _port = 0;
    int _backoffMs = kMinReconnectMs;
};
