#pragma once

#include <QString>

class DatabaseManager;

class ChatMemberTable
{
public:
    explicit ChatMemberTable(DatabaseManager *db);

    bool add(int chatId, int userId, const QString &role = "member");
    bool isMember(int chatId, int userId);
    bool remove(int chatId, int userId);
    bool updateLastRead(int chatId, int userId, int messageId);
    int lastRead(int chatId, int userId);
    int readUpToByOthers(int chatId, int userId);
    bool setCustomName(int chatId, int userId, const QString &name);
    bool addMembers(int chatId, const QList<int> &userIds, int ownerId);
    QList<int> peerIdsOf(int userId);
    QList<int> memberIds(int chatId);
    int memberCount(int chatId);
    QString role(int chatId, int userId);
    bool setRole(int chatId, int userId, const QString &role);
    int oldestMember(int chatId, int excludeUserId);
    QList<int> adminIds(int chatId);

private:
    DatabaseManager *_db;
};
