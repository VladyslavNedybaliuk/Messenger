#pragma once

#include "../models/Message.hpp"

#include <QDateTime>
#include <QList>
#include <QSqlQuery>
#include <QString>

class DatabaseManager;

class MessageTable
{
public:
    explicit MessageTable(DatabaseManager *db);

    bool upsert(const Message &message);
    bool upsertMany(const QList<Message> &messages);
    int insertPending(int chatId, int senderId, const QString &content, int replyToId = -1);
    Message findByLocalId(int localId);
    Message findByServerId(int chatId, int serverId);
    QList<Message> findByChatId(int chatId, int limit = 30, int offset = 0);
    bool updateContent(int messageId, const QString &newContent);
    bool markSent(Message &message);
    bool softDelete(int messageId);

private:
    static Message fromQuery(const QSqlQuery &q);

private:
    DatabaseManager *_db;
};
