#pragma once

#include <QDateTime>
#include <QList>
#include <QString>

#include "../models/Message.hpp"

class DatabaseManager;

class MessageTable
{
public:
    explicit MessageTable(DatabaseManager *db);

    Message insert(int chatId,
                   int senderId,
                   const QString &content,
                   int replyToId = -1,
                   Message::Type type = Message::Type::Text);
    Message findById(int messageId);
    QList<Message> findByChatId(int chatId, int limit, int offset);
    QList<Message> findPage(int chatId, int beforeId, int afterId, int limit);
    QList<Message> search(const QList<int> &chatIds, const QString &query, int limit);
    bool updateContent(int messageId, const QString &newContent);
    bool softDelete(int messageId);
    QList<Message> findByIds(const QList<int> &ids);

private:
    DatabaseManager *_db;
};
