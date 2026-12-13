#pragma once

#include "Chat.hpp"

#include <QList>
#include <QSqlQuery>
#include <optional>
class DatabaseManager;

class ChatTable
{
public:
    explicit ChatTable(DatabaseManager *db);

    bool upsert(const Chat &chat);
    bool upsertMany(const QList<Chat> &chats);
    std::optional<Chat> findById(int chatId);
    QList<Chat> findAll();

    bool updateLastMessage(int chatId, int serverMessageId);
    bool incrementUnread(int chatId);
    bool resetUnread(int chatId);
    bool setPinned(int chatId, bool pinned);
    bool rename(int chatId, const QString &name);
    qint64 avatarVersion(int chatId);
    bool setAvatarVersion(int chatId, qint64 version);
    bool remove(int chatId);

private:
    static Chat fromQuery(const QSqlQuery &q);
    DatabaseManager *_db;
};
