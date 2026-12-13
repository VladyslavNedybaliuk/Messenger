#include "ChatTable.hpp"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

#include "DatabaseManager.hpp"

ChatTable::ChatTable(DatabaseManager *db)
    : _db(db)
{}

bool ChatTable::upsert(const Chat &chat)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare(R"(
        INSERT INTO chats (id, type, name, peer_id, owner_id,
                           last_message_id, avatar_version, unread_count)
        VALUES (?, ?, ?, ?, ?, ?, ?, ?)
        ON CONFLICT(id) DO UPDATE SET
            type           = excluded.type,
            name           = excluded.name,
            peer_id        = excluded.peer_id,
            owner_id       = excluded.owner_id,
            avatar_version = excluded.avatar_version,
            unread_count   = excluded.unread_count,
            last_message_id = MAX(last_message_id,
                                         excluded.last_message_id)
    )");
    query.addBindValue(chat.id);
    query.addBindValue(static_cast<int>(chat.type));
    query.addBindValue(chat.name);
    query.addBindValue(chat.peerId < 0 ? QVariant() : QVariant(chat.peerId));
    query.addBindValue(chat.ownerId < 0 ? QVariant() : QVariant(chat.ownerId));
    query.addBindValue(chat.lastMessageId < 0 ? 0 : chat.lastMessageId);
    query.addBindValue(chat.avatarVersion);
    query.addBindValue(qMax(0, chat.unreadCount));

    if (!query.exec()) {
        qWarning() << "Chat upsert error:" << query.lastError().text();
        return false;
    }
    return true;
}

bool ChatTable::upsertMany(const QList<Chat> &chats)
{
    auto &db = _db->getDatabase();
    if (!db.transaction())
        return false;

    for (const Chat &c : chats) {
        if (!upsert(c)) {
            db.rollback();
            return false;
        }
    }
    return db.commit();
}

Chat ChatTable::fromQuery(const QSqlQuery &q)
{
    Chat chat;
    chat.id = q.value(0).toInt();
    chat.type = static_cast<Chat::Type>(q.value(1).toInt());
    chat.name = q.value(2).toString();
    chat.peerId = q.value(3).isNull() ? -1 : q.value(3).toInt();
    chat.ownerId = q.value(4).isNull() ? -1 : q.value(4).toInt();
    chat.lastMessageId = q.value(5).toInt();
    chat.avatarVersion = (chat.type == Chat::Type::Direct ? q.value(7) : q.value(6)).toLongLong();
    chat.pinned = q.value(8).toBool();
    chat.unreadCount = q.value(9).toInt();
    return chat;
}

static const char *kSelectChat = R"(
    SELECT c.id, c.type,
           CASE WHEN c.type = 0 THEN COALESCE(u.name, c.name) ELSE c.name END,
           c.peer_id, c.owner_id, c.last_message_id, c.avatar_version,
           COALESCE(u.avatar_version, 0),
           c.pinned, c.unread_count
    FROM chats c
    LEFT JOIN users u ON u.id = c.peer_id
)";

std::optional<Chat> ChatTable::findById(int chatId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare(QString(kSelectChat) + " WHERE c.id = ?");
    query.addBindValue(chatId);

    if (!query.exec() || !query.next())
        return std::nullopt;
    return fromQuery(query);
}

QList<Chat> ChatTable::findAll()
{
    QList<Chat> result;
    QSqlQuery query(_db->getDatabase());
    if (!query.exec(QString(kSelectChat) + " ORDER BY c.pinned DESC, c.last_message_id DESC")) {
        qWarning() << "Chat findAll error:" << query.lastError().text();
        return result;
    }
    while (query.next())
        result.append(fromQuery(query));
    return result;
}

bool ChatTable::updateLastMessage(int chatId, int serverMessageId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE chats SET last_message_id = MAX(last_message_id, ?) "
                  "WHERE id = ?");
    query.addBindValue(serverMessageId);
    query.addBindValue(chatId);
    if (!query.exec()) {
        qWarning() << "Update last message error:" << query.lastError().text();
        return false;
    }
    return true;
}

bool ChatTable::incrementUnread(int chatId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE chats SET unread_count = unread_count + 1 WHERE id = ?");
    query.addBindValue(chatId);
    return query.exec();
}

bool ChatTable::resetUnread(int chatId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE chats SET unread_count = 0 WHERE id = ?");
    query.addBindValue(chatId);
    return query.exec();
}

bool ChatTable::setPinned(int chatId, bool pinned)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE chats SET pinned = ? WHERE id = ?");
    query.addBindValue(pinned ? 1 : 0);
    query.addBindValue(chatId);
    return query.exec();
}

bool ChatTable::rename(int chatId, const QString &name)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE chats SET name = ? WHERE id = ?");
    query.addBindValue(name);
    query.addBindValue(chatId);
    return query.exec();
}

qint64 ChatTable::avatarVersion(int chatId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT avatar_version FROM chats WHERE id = ?");
    query.addBindValue(chatId);
    if (query.exec() && query.next())
        return query.value(0).toLongLong();
    return 0;
}

bool ChatTable::setAvatarVersion(int chatId, qint64 version)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE chats SET avatar_version = ? WHERE id = ?");
    query.addBindValue(version);
    query.addBindValue(chatId);
    return query.exec();
}

bool ChatTable::remove(int chatId)
{
    auto &db = _db->getDatabase();
    if (!db.transaction())
        return false;

    QSqlQuery query(db);
    query.prepare("DELETE FROM messages WHERE chat_id = ?");
    query.addBindValue(chatId);
    bool ok = query.exec();

    if (ok) {
        query.prepare("DELETE FROM chats WHERE id = ?");
        query.addBindValue(chatId);
        ok = query.exec() && query.numRowsAffected() > 0;
    }
    return ok ? db.commit() : (db.rollback(), false);
}
