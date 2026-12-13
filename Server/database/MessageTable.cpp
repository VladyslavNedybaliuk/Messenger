#include "MessageTable.hpp"
#include "DatabaseManager.hpp"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QTimeZone>
#include <QVariant>
#include <algorithm>

MessageTable::MessageTable(DatabaseManager *db)
    : _db(db)
{}

namespace {

const char *kColumns = "id, chat_id, sender_id, content, type, edited_at, created_at, reply_to_id";

QDateTime fromDb(const QVariant &v)
{
    if (v.isNull())
        return {};
    return QDateTime::fromSecsSinceEpoch(v.toLongLong(), QTimeZone::UTC);
}

Message readMessage(const QSqlQuery &q)
{
    Message msg;
    msg.serverId = q.value(0).toInt();
    msg.chatId = q.value(1).toInt();
    msg.senderId = q.value(2).toInt();
    msg.content = q.value(3).toString();
    msg.type = static_cast<Message::Type>(q.value(4).toInt());
    msg.editedAt = q.value(5).isNull() ? 0 : q.value(5).toLongLong();
    msg.createdAt = q.value(6).toLongLong();
    msg.replyToId = q.value(7).isNull() ? -1 : q.value(7).toInt();
    return msg;
}

}

Message MessageTable::insert(int chatId,
                             int senderId,
                             const QString &content,
                             int replyToId,
                             Message::Type type)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("INSERT INTO messages (chat_id, sender_id, content, type, created_at, reply_to_id) "
                  "VALUES (?, ?, ?, ?, ?, ?)");
    query.addBindValue(chatId);
    query.addBindValue(senderId);
    query.addBindValue(content);
    query.addBindValue(static_cast<int>(type));
    query.addBindValue(QDateTime::currentSecsSinceEpoch());
    query.addBindValue(replyToId > 0 ? QVariant(replyToId) : QVariant());

    if (!query.exec()) {
        qWarning() << "Insert message error:" << query.lastError().text();
        return {};
    }
    return findById(query.lastInsertId().toInt());
}

Message MessageTable::findById(int messageId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare(QString("SELECT %1 FROM messages WHERE id = ?").arg(kColumns));
    query.addBindValue(messageId);

    if (!query.exec()) {
        qWarning() << "Find message error:" << query.lastError().text();
        return {};
    }
    return query.next() ? readMessage(query) : Message{};
}

QList<Message> MessageTable::findByChatId(int chatId, int limit, int offset)
{
    QList<Message> result;
    QSqlQuery query(_db->getDatabase());
    query.prepare(QString("SELECT %1 FROM messages "
                          "WHERE chat_id = ? AND deleted_at IS NULL "
                          "ORDER BY id DESC LIMIT ? OFFSET ?")
                      .arg(kColumns));
    query.addBindValue(chatId);
    query.addBindValue(limit);
    query.addBindValue(offset);

    if (!query.exec()) {
        qWarning() << "Find messages by chat error:" << query.lastError().text();
        return result;
    }

    while (query.next())
        result.append(readMessage(query));

    std::reverse(result.begin(), result.end());
    return result;
}

QList<Message> MessageTable::findPage(int chatId, int beforeId, int afterId, int limit)
{
    QList<Message> result;
    QSqlQuery query(_db->getDatabase());

    const bool newer = afterId > 0;
    QString sql = QString("SELECT %1 FROM messages WHERE chat_id = ? AND deleted_at IS NULL").arg(kColumns);
    if (newer)
        sql += " AND id > ? ORDER BY id ASC LIMIT ?";
    else if (beforeId > 0)
        sql += " AND id < ? ORDER BY id DESC LIMIT ?";
    else
        sql += " ORDER BY id DESC LIMIT ?";

    query.prepare(sql);
    query.addBindValue(chatId);
    if (newer)
        query.addBindValue(afterId);
    else if (beforeId > 0)
        query.addBindValue(beforeId);
    query.addBindValue(limit);

    if (!query.exec()) {
        qWarning() << "Find message page error:" << query.lastError().text();
        return result;
    }

    while (query.next())
        result.append(readMessage(query));

    if (!newer)
        std::reverse(result.begin(), result.end());
    return result;
}

QList<Message> MessageTable::search(const QList<int> &chatIds, const QString &needleText, int limit)
{
    QList<Message> result;
    const QString needle = needleText.trimmed().toCaseFolded();
    if (chatIds.isEmpty() || needle.isEmpty())
        return result;

    const QString placeholders = QStringList(chatIds.size(), "?").join(",");
    QSqlQuery query(_db->getDatabase());
    query.prepare(QString("SELECT %1 FROM messages "
                          "WHERE chat_id IN (%2) AND deleted_at IS NULL "
                          "ORDER BY id DESC LIMIT 5000")
                      .arg(kColumns, placeholders));
    for (int id : chatIds)
        query.addBindValue(id);

    if (!query.exec()) {
        qWarning() << "Search messages error:" << query.lastError().text();
        return result;
    }

    while (query.next() && result.size() < limit) {
        Message m = readMessage(query);
        if (m.content.toCaseFolded().contains(needle))
            result.append(m);
    }
    return result;
}

QList<Message> MessageTable::findByIds(const QList<int> &ids)
{
    QList<Message> result;
    if (ids.isEmpty())
        return result;

    const QString placeholders = QStringList(ids.size(), "?").join(",");

    QSqlQuery query(_db->getDatabase());
    query.prepare(QString("SELECT %1 FROM messages "
                          "WHERE id IN (%2) AND deleted_at IS NULL ORDER BY id")
                      .arg(kColumns, placeholders));
    for (int id : ids)
        query.addBindValue(id);

    if (!query.exec()) {
        qWarning() << "Find messages by ids error:" << query.lastError().text();
        return result;
    }

    while (query.next())
        result.append(readMessage(query));
    return result;
}

bool MessageTable::updateContent(int messageId, const QString &newContent)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE messages SET content = ?, edited_at = ? WHERE id = ?");
    query.addBindValue(newContent);
    query.addBindValue(QDateTime::currentSecsSinceEpoch());
    query.addBindValue(messageId);

    if (!query.exec()) {
        qWarning() << "Update message error:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

bool MessageTable::softDelete(int messageId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE messages SET deleted_at = ? WHERE id = ?");
    query.addBindValue(QDateTime::currentSecsSinceEpoch());
    query.addBindValue(messageId);

    if (!query.exec()) {
        qWarning() << "Soft delete message error:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}
