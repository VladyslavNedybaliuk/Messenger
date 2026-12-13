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
    bool setCustomName(int chatId, int userId, const QString &name);

private:
    DatabaseManager *_db;
};
