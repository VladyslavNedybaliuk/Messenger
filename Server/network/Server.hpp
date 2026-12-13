#pragma once

#include "../handlers/HandlerRegistry.hpp"
#include "ClientSession.hpp"
#include "PresenceEntry.hpp"

#include <QSslServer>
#include <QTcpServer>
#include <QTcpSocket>

class Server : public QSslServer
{
    Q_OBJECT

public:
    explicit Server(HandlerRegistry &handlerRegistry,
                    UserService *userService,
                    ChatService *chatService,
                    QObject *parent = nullptr);

    bool startServer(quint16 port);

private slots:
    void onNewConnection();
    void onPush(int userId, const Response &response);
    void onSessionDisconnected(ClientSession *session);
    void onSessionLoggedOut(ClientSession *session, int userId);
    void onSessionPresenceRequested(ClientSession *session, const QList<int> &userIds);
    void markOfflineIfLast(int userId);

private:
    bool loadTlsConfiguration();
    void onSessionAuthenticated(ClientSession *session);
    bool isOnline(int userId) const;
    QList<PresenceEntry> presenceEntries(const QList<int> &userIds) const;
    void notifyPresence(int userId, bool online, qint64 lastSeen);

private:
    HandlerRegistry &_registry;
    UserService *_userService;
    ChatService *_chatService;
    QList<ClientSession *> sessions;
};
