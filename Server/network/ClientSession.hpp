#pragma once

#include "../handlers/HandlerRegistry.hpp"
#include "ClientConnection.hpp"
#include "MessageTypes.hpp"

#include <QObject>
#include <QTcpSocket>

class ClientSession : public QObject
{
    Q_OBJECT
public:
    explicit ClientSession(QTcpSocket *socket,
                           HandlerRegistry &handlerRegistry,
                           QObject *parent = nullptr);

    int userId() const { return _userId; }
    void setUserId(int id) { _userId = id; }
    void sendMessage(MessageType type, const QByteArray &payload);

signals:
    void pushRequested(int, Response);
    void authenticated(ClientSession *self);
    void loggedOut(ClientSession *self, int userId);
    void presenceRequested(ClientSession *self, const QList<int> &userIds);
    void disconnected(ClientSession *self);

private slots:
    void onMessage(MessageType type, const QByteArray &payload);

private:
    void processBuffer();
    HandlerResult handleMessage(MessageType type, const QByteArray &payload);

private:
    ClientConnection *_clientConnection;
    QByteArray buffer;
    QTcpSocket *socket;
    HandlerRegistry &_registry;
    int _userId = -1;
};
