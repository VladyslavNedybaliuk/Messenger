#pragma once

#include "../network/Client.hpp"

#include <QList>
#include <QObject>

class UserService : public QObject
{
    Q_OBJECT

public:
    UserService(Client *client,
                UserModel *userModel,
                ChatModel *chatModel,
                SearchModel *searchModel,
                QObject *parent = nullptr);

private slots:
    void requestUsers(const QList<int> &ids);
    void requestPresence(const QList<int> &ids);
    void requestUserAvatar(int userId);
    void requestProfile(int userId);

private:
    Client *_client;
    UserModel *_userModel;
    ChatModel *_chatModel;
    SearchModel *_searchModel;
};
