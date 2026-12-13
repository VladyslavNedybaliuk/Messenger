#pragma once

#include "../network/Client.hpp"
#include "Chat.hpp"

#include <QList>
#include <QObject>

class SearchService : public QObject
{
    Q_OBJECT

public:
    explicit SearchService(Client *client,
                           SearchModel *searchModel,
                           AvatarStorage *avatarStorage,
                           QObject *parent = nullptr);

    void search(const QString &query);

private slots:
    void requestChatAvatar(int chatId);

private:
    Client *_client;
    SearchModel *_searchModel;
    AvatarStorage *_avatarStorage;
};
