#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

#include "ChatTable.hpp"
#include "DatabaseManager.hpp"

ChatTable::ChatTable(DatabaseManager *db)
    : _db(db)
{}

Chat ChatTable::createDirect()
{
    Chat chat;

    QSqlQuery query(_db->getDatabase());
    query.prepare("INSERT INTO chats (type) VALUES ('0')");
    if (!query.exec()) {
        qDebug() << "Create direct chat error:" << query.lastError().text();
        return chat;
    }

    chat.id = query.lastInsertId().toInt();
    chat.type = Chat::Type::Direct;
    return chat;
}

int ChatTable::createGroup(const QString &name, int ownerId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("INSERT INTO chats (type, name, owner_id) VALUES ('1', ?, ?)");
    query.addBindValue(name);
    query.addBindValue(ownerId);
    if (!query.exec()) {
        qDebug() << "Create group chat error:" << query.lastError().text();
        return -1;
    }
    return query.lastInsertId().toInt();
}

Chat ChatTable::findById(int chatId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT id, type, name, owner_id, last_message_id FROM chats WHERE id = ?");
    query.addBindValue(chatId);
    Chat chat{-1, Chat::Type::Direct, "", -1, -1};
    if (!query.exec()) {
        qDebug() << "Find chat error:" << query.lastError().text();
        return chat;
    }
    if (query.next()) {
        chat.id = query.value(0).toInt();
        chat.type = static_cast<Chat::Type>(query.value(1).toInt());
        chat.name = query.value(2).toString();
        chat.ownerId = query.value(3).isNull() ? -1 : query.value(3).toInt();
        chat.lastMessageId = query.value(4).isNull() ? -1 : query.value(4).toInt();
    }
    return chat;
}

bool ChatTable::bumpAvatarVersion(int chatId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE chats SET avatar_version = avatar_version + 1 WHERE id = ?");
    query.addBindValue(chatId);

    if (!query.exec()) {
        qDebug() << "Bump chat avatar version error:" << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

QString ChatTable::description(int chatId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT description FROM chats WHERE id = ?");
    query.addBindValue(chatId);
    if (query.exec() && query.next())
        return query.value(0).toString();
    return {};
}

bool ChatTable::setDescription(int chatId, const QString &text)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE chats SET description = ? WHERE id = ?");
    query.addBindValue(text);
    query.addBindValue(chatId);
    if (!query.exec()) {
        qDebug() << "Set chat description error:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

qint64 ChatTable::getAvatarVersion(int chatId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT avatar_version FROM chats WHERE id = ?");
    query.addBindValue(chatId);

    if (!query.exec()) {
        qDebug() << "Get chatId avatar version error:" << query.lastError().text();
        return 0;
    }

    if (query.next())
        return query.value(0).toLongLong();

    return 0;
}

int ChatTable::otherMemberId(int chatId, int userId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT user_id FROM chat_members WHERE chat_id = ? AND user_id != ? LIMIT 1");
    query.addBindValue(chatId);
    query.addBindValue(userId);
    if (query.exec() && query.next())
        return query.value(0).toInt();
    return -1;
}

Chat ChatTable::findDirectChat(int userA, int userB)
{
    Chat chat;

    QSqlQuery query(_db->getDatabase());
    query.prepare(R"(
        SELECT c.id, c.type, c.name, c.owner_id, c.last_message_id
        FROM chats c
        JOIN chat_members cm1 ON cm1.chat_id = c.id
        JOIN chat_members cm2 ON cm2.chat_id = c.id
        WHERE c.type = ?
          AND cm1.user_id = ?
          AND cm2.user_id = ?
        LIMIT 1
    )");
    query.addBindValue(static_cast<int>(Chat::Type::Direct));
    query.addBindValue(userA);
    query.addBindValue(userB);

    if (!query.exec()) {
        qDebug() << "Find direct chat error:" << query.lastError().text();
        return chat;
    }

    if (!query.next())
        return chat;

    chat.id = query.value(0).toInt();
    chat.type = static_cast<Chat::Type>(query.value(1).toInt());
    chat.name = query.value(2).toString();
    chat.ownerId = query.value(3).isNull() ? -1 : query.value(3).toInt();
    chat.lastMessageId = query.value(4).isNull() ? -1 : query.value(4).toInt();
    return chat;
}

bool ChatTable::updateLastMessage(int chatId, int messageId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE chats SET last_message_id = ? WHERE id = ?");
    query.addBindValue(messageId);
    query.addBindValue(chatId);
    if (!query.exec()) {
        qDebug() << "Update last message error:" << query.lastError().text();
        return false;
    }
    return true;
}

QList<Chat> ChatTable::findByUserId(int userId)
{
    QList<Chat> result;
    QSqlQuery query(_db->getDatabase());
    query.prepare(R"(
        SELECT c.id, c.type, c.name, c.owner_id, c.avatar_version, c.last_message_id,
               CASE WHEN c.type = 0 THEN (
                   SELECT cm2.user_id
                   FROM chat_members cm2
                   WHERE cm2.chat_id = c.id AND cm2.user_id != ?
                   LIMIT 1
               ) END AS peer_id,
               (SELECT COUNT(*) FROM messages m
                WHERE m.chat_id = c.id AND m.id > cm.last_read_message_id
                  AND m.sender_id != cm.user_id AND m.type = 0 AND m.deleted_at IS NULL) AS unread,
               (SELECT COALESCE(MIN(cm3.last_read_message_id), 0) FROM chat_members cm3
                WHERE cm3.chat_id = c.id AND cm3.user_id != cm.user_id) AS read_up_to
        FROM chats c
        JOIN chat_members cm ON cm.chat_id = c.id
        WHERE cm.user_id = ?
        ORDER BY c.last_message_id DESC
    )");
    query.addBindValue(userId);
    query.addBindValue(userId);

    if (!query.exec()) {
        qWarning() << "findByUserId error:" << query.lastError().text();
        return result;
    }

    while (query.next()) {
        Chat chat;
        chat.id = query.value(0).toInt();
        chat.type = static_cast<Chat::Type>(query.value(1).toInt());
        chat.name = query.value(2).toString();
        chat.ownerId = query.value(3).isNull() ? -1 : query.value(3).toInt();
        chat.avatarVersion = query.value(4).toLongLong();
        chat.lastMessageId = query.value(5).isNull() ? -1 : query.value(5).toInt();
        chat.peerId = query.value(6).isNull() ? -1 : query.value(6).toInt();
        chat.unreadCount = query.value(7).toInt();
        chat.readUpTo = query.value(8).toInt();

        result.append(chat);
    }
    return result;
}

QList<Chat> ChatTable::search(const QString &query, int currentUserId, int limit)
{
    QList<Chat> result;
    QSqlQuery sqlQuery(_db->getDatabase());
    sqlQuery.prepare(R"(
        SELECT c.id, c.type, c.name, c.owner_id, c.last_message_id, c.avatar_version
        FROM chats c
        JOIN chat_members cm ON cm.chat_id = c.id
        WHERE cm.user_id = ?
          AND c.type = 1
        ORDER BY c.last_message_id DESC
    )");
    sqlQuery.addBindValue(currentUserId);

    if (!sqlQuery.exec()) {
        qDebug() << "Search chats error:" << sqlQuery.lastError().text();
        return result;
    }

    const QString needle = query.trimmed().toCaseFolded();
    if (needle.isEmpty() || limit <= 0)
        return result;

    while (sqlQuery.next()) {
        Chat chat;
        chat.id = sqlQuery.value(0).toInt();
        chat.type = static_cast<Chat::Type>(sqlQuery.value(1).toInt());
        chat.name = sqlQuery.value(2).toString();
        chat.ownerId = sqlQuery.value(3).isNull() ? -1 : sqlQuery.value(3).toInt();
        chat.lastMessageId = sqlQuery.value(4).isNull() ? -1 : sqlQuery.value(4).toInt();
        chat.avatarVersion = sqlQuery.value(5).toLongLong();

        if (!chat.name.toCaseFolded().contains(needle))
            continue;

        result.append(chat);
        if (result.size() >= limit)
            break;
    }
    return result;
}

bool ChatTable::setOwner(int chatId, int ownerId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE chats SET owner_id = ? WHERE id = ?");
    query.addBindValue(ownerId);
    query.addBindValue(chatId);

    if (!query.exec()) {
        qDebug() << "Set owner error:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

bool ChatTable::setName(int chatId, const QString &name)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE chats SET name = ? WHERE id = ? AND type = 1");
    query.addBindValue(name);
    query.addBindValue(chatId);

    if (!query.exec()) {
        qDebug() << "Set name error:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

bool ChatTable::remove(int chatId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("DELETE FROM chats WHERE id = ?");
    query.addBindValue(chatId);

    if (!query.exec()) {
        qDebug() << "Remove chat error:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}
