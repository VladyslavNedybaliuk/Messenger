#include "MessageTable.hpp"
#include "DatabaseManager.hpp"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

MessageTable::MessageTable(DatabaseManager *db)
    : _db(db)
{}

static const char *kSelectMessage = R"(
    SELECT local_id, server_id, chat_id, sender_id, content, type, timestamp, edited_at, status, reply_to
    FROM messages
)";

bool MessageTable::upsert(const Message &m)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare(R"(
        INSERT INTO messages (server_id, chat_id, sender_id, content, type, timestamp, edited_at, status, reply_to)
        VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)
        ON CONFLICT(chat_id, server_id) WHERE server_id IS NOT NULL
        DO UPDATE SET
            content   = excluded.content,
            edited_at = excluded.edited_at,
            timestamp = excluded.timestamp,
            status    = excluded.status,
            reply_to  = excluded.reply_to
    )");
    query.addBindValue(m.serverId);
    query.addBindValue(m.chatId);
    query.addBindValue(m.senderId);
    query.addBindValue(m.content);
    query.addBindValue(static_cast<int>(m.type));
    query.addBindValue(m.createdAt);
    query.addBindValue(m.editedAt > 0 ? QVariant(m.editedAt) : QVariant());
    query.addBindValue(static_cast<int>(Message::Status::Sent));
    query.addBindValue(m.replyToId > 0 ? QVariant(m.replyToId) : QVariant());

    if (!query.exec()) {
        qWarning() << "Message upsert error:" << query.lastError().text();
        return false;
    }
    return true;
}

bool MessageTable::upsertMany(const QList<Message> &messages)
{
    auto &db = _db->getDatabase();
    if (!db.transaction())
        return false;

    for (const Message &m : messages) {
        if (!upsert(m)) {
            db.rollback();
            return false;
        }
    }
    return db.commit();
}

int MessageTable::insertPending(int chatId, int senderId, const QString &content, int replyToId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("INSERT INTO messages (chat_id, sender_id, content, type, timestamp, status, reply_to) "
                  "VALUES (?, ?, ?, ?, ?, ?, ?)");
    query.addBindValue(chatId);
    query.addBindValue(senderId);
    query.addBindValue(content);
    query.addBindValue(static_cast<int>(Message::Type::Text));
    query.addBindValue(QDateTime::currentSecsSinceEpoch());
    query.addBindValue(static_cast<int>(Message::Status::Sending));
    query.addBindValue(replyToId > 0 ? QVariant(replyToId) : QVariant());

    if (!query.exec()) {
        qWarning() << "Insert pending error:" << query.lastError().text();
        return -1;
    }
    return query.lastInsertId().toInt();
}

Message MessageTable::fromQuery(const QSqlQuery &q)
{
    Message msg;
    msg.localId = q.value(0).toInt();
    msg.serverId = q.value(1).isNull() ? -1 : q.value(1).toInt();
    msg.chatId = q.value(2).toInt();
    msg.senderId = q.value(3).toInt();
    msg.content = q.value(4).toString();
    msg.type = static_cast<Message::Type>(q.value(5).toInt());
    msg.createdAt = q.value(6).toLongLong();
    msg.editedAt = q.value(7).isNull() ? 0 : q.value(7).toLongLong();
    msg.status = static_cast<Message::Status>(q.value(8).toInt());
    msg.replyToId = q.value(9).isNull() ? -1 : q.value(9).toInt();
    return msg;
}

Message MessageTable::findByLocalId(int localId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare(QString(kSelectMessage) + " WHERE local_id = ?");
    query.addBindValue(localId);

    if (!query.exec()) {
        qWarning() << "Find message by local id error:" << query.lastError().text();
        return {};
    }
    return query.next() ? fromQuery(query) : Message{};
}

Message MessageTable::findByServerId(int chatId, int serverId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare(QString(kSelectMessage) + " WHERE chat_id = ? AND server_id = ?");
    query.addBindValue(chatId);
    query.addBindValue(serverId);

    if (!query.exec()) {
        qWarning() << "Find message by server id error:" << query.lastError().text();
        return {};
    }
    return query.next() ? fromQuery(query) : Message{};
}

QList<Message> MessageTable::findByChatId(int chatId, int limit, int offset)
{
    QList<Message> result;
    QSqlQuery query(_db->getDatabase());
    query.prepare(QString(kSelectMessage)
                  + R"(
        WHERE chat_id = ?
        ORDER BY timestamp DESC, (server_id IS NULL) DESC, server_id DESC, local_id DESC
        LIMIT ? OFFSET ?
    )");
    query.addBindValue(chatId);
    query.addBindValue(limit);
    query.addBindValue(offset);

    if (!query.exec()) {
        qWarning() << "Find messages by chat error:" << query.lastError().text();
        return result;
    }

    while (query.next())
        result.append(fromQuery(query));

    std::reverse(result.begin(), result.end());
    return result;
}

bool MessageTable::updateContent(int messageId, const QString &newContent)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE messages SET content = ?, edited_at = CURRENT_TIMESTAMP WHERE id = ?");
    query.addBindValue(newContent);
    query.addBindValue(messageId);
    if (!query.exec()) {
        qDebug() << "Update message error:" << query.lastError().text();
        return false;
    }
    return true;
}

bool MessageTable::markSent(Message &message)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE messages "
                  "SET chat_id = ?, server_id = ?, timestamp = ?, status = ? "
                  "WHERE local_id = ? "
                  "AND NOT EXISTS (SELECT 1 FROM messages m2 "
                  "                WHERE m2.chat_id = ? AND m2.server_id = ?)");
    query.addBindValue(message.chatId);
    query.addBindValue(message.serverId);
    query.addBindValue(message.createdAt);
    query.addBindValue(static_cast<int>(Message::Status::Sent));
    query.addBindValue(message.localId);
    query.addBindValue(message.chatId);
    query.addBindValue(message.serverId);

    if (!query.exec()) {
        qWarning() << "Mark sent error:" << query.lastError().text();
        return false;
    }

    return true;
}

bool MessageTable::softDelete(int messageId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE messages SET deleted_at = CURRENT_TIMESTAMP WHERE id = ?");
    query.addBindValue(messageId);
    if (!query.exec()) {
        qDebug() << "Soft delete message error:" << query.lastError().text();
        return false;
    }
    return true;
}
