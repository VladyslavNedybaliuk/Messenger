#pragma once

#include <QList>
#include <QString>

#include "../database/DatabaseManager.hpp"
#include "../models/Chat.hpp"

class ChatTable
{
public:
    explicit ChatTable(DatabaseManager *db);

    Chat createDirect();
    int createGroup(const QString &name, int ownerId);
    int otherMemberId(int chatId, int userId);

    Chat findById(int chatId);
    Chat findDirectChat(int userA, int userB);
    qint64 getAvatarVersion(int chatId);

    QList<Chat> findByUserId(int userId);
    QList<Chat> search(const QString &query, int currentUserId, int limit);

    bool updateLastMessage(int chatId, int messageId);
    bool setOwner(int chatId, int ownerId);
    bool setName(int chatId, const QString &name);
    bool bumpAvatarVersion(int chatId);
    QString description(int chatId);
    bool setDescription(int chatId, const QString &text);
    bool remove(int chatId);

private:
    DatabaseManager *_db;
};
