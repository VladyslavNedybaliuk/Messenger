#include "ChatMemberTable.hpp"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

#include "DatabaseManager.hpp"

ChatMemberTable::ChatMemberTable(DatabaseManager *db)
    : _db(db)
{}

bool ChatMemberTable::add(int chatId, int userId, const QString &role)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("INSERT INTO chat_members (chat_id, user_id, role, last_read_message_id) "
                  "VALUES (?, ?, ?, COALESCE((SELECT last_message_id FROM chats WHERE id = ?), 0))");
    query.addBindValue(chatId);
    query.addBindValue(userId);
    query.addBindValue(role);
    query.addBindValue(chatId);

    if (!query.exec()) {
        qWarning() << "Add chat member error:" << query.lastError().text();
        return false;
    }
    return true;
}

bool ChatMemberTable::addMembers(int chatId, const QList<int> &userIds, int ownerId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("INSERT OR IGNORE INTO chat_members (chat_id, user_id, role) VALUES (?, ?, ?)");

    for (int id : userIds) {
        query.addBindValue(chatId);
        query.addBindValue(id);
        query.addBindValue(id == ownerId ? QStringLiteral("owner") : QStringLiteral("member"));

        if (!query.exec()) {
            qWarning() << "Add members error:" << query.lastError().text();
            return false;
        }
    }
    return true;
}

bool ChatMemberTable::isMember(int chatId, int userId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT 1 FROM chat_members WHERE chat_id = ? AND user_id = ? LIMIT 1");
    query.addBindValue(chatId);
    query.addBindValue(userId);

    if (!query.exec()) {
        qWarning() << "Is member error:" << query.lastError().text();
        return false;
    }
    return query.next();
}

QList<int> ChatMemberTable::memberIds(int chatId)
{
    QList<int> result;
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT user_id FROM chat_members WHERE chat_id = ?");
    query.addBindValue(chatId);

    if (!query.exec()) {
        qWarning() << "memberIds error:" << query.lastError().text();
        return result;
    }
    while (query.next())
        result.append(query.value(0).toInt());
    return result;
}

int ChatMemberTable::memberCount(int chatId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT COUNT(*) FROM chat_members WHERE chat_id = ?");
    query.addBindValue(chatId);

    if (!query.exec() || !query.next()) {
        qWarning() << "memberCount error:" << query.lastError().text();
        return 0;
    }
    return query.value(0).toInt();
}

QString ChatMemberTable::role(int chatId, int userId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT role FROM chat_members WHERE chat_id = ? AND user_id = ?");
    query.addBindValue(chatId);
    query.addBindValue(userId);

    if (query.exec() && query.next())
        return query.value(0).toString();
    return {};
}

bool ChatMemberTable::setRole(int chatId, int userId, const QString &role)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE chat_members SET role = ? WHERE chat_id = ? AND user_id = ?");
    query.addBindValue(role);
    query.addBindValue(chatId);
    query.addBindValue(userId);

    if (!query.exec()) {
        qWarning() << "setRole error:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

int ChatMemberTable::oldestMember(int chatId, int excludeUserId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT user_id FROM chat_members WHERE chat_id = ? AND user_id != ? "
                  "ORDER BY (role = 'admin') DESC, joined_at ASC, user_id ASC LIMIT 1");
    query.addBindValue(chatId);
    query.addBindValue(excludeUserId);

    if (query.exec() && query.next())
        return query.value(0).toInt();
    return -1;
}

QList<int> ChatMemberTable::adminIds(int chatId)
{
    QList<int> ids;
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT user_id FROM chat_members WHERE chat_id = ? AND role = 'admin' ORDER BY user_id");
    query.addBindValue(chatId);
    if (query.exec())
        while (query.next())
            ids.append(query.value(0).toInt());
    return ids;
}

bool ChatMemberTable::setCustomName(int chatId, int userId, const QString &name)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE chat_members SET custom_name = ? WHERE chat_id = ? AND user_id = ?");
    query.addBindValue(name.isEmpty() ? QVariant(QMetaType(QMetaType::QString)) : QVariant(name));
    query.addBindValue(chatId);
    query.addBindValue(userId);

    if (!query.exec()) {
        qWarning() << "Set custom name error:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

bool ChatMemberTable::remove(int chatId, int userId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("DELETE FROM chat_members WHERE chat_id = ? AND user_id = ?");
    query.addBindValue(chatId);
    query.addBindValue(userId);

    if (!query.exec()) {
        qWarning() << "Remove member error:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

bool ChatMemberTable::updateLastRead(int chatId, int userId, int messageId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE chat_members "
                  "SET last_read_message_id = MAX(last_read_message_id, ?) "
                  "WHERE chat_id = ? AND user_id = ?");
    query.addBindValue(messageId);
    query.addBindValue(chatId);
    query.addBindValue(userId);

    if (!query.exec()) {
        qWarning() << "Update last read error:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

int ChatMemberTable::lastRead(int chatId, int userId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT last_read_message_id FROM chat_members WHERE chat_id = ? AND user_id = ?");
    query.addBindValue(chatId);
    query.addBindValue(userId);
    return query.exec() && query.next() ? query.value(0).toInt() : 0;
}

int ChatMemberTable::readUpToByOthers(int chatId, int userId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT COALESCE(MIN(last_read_message_id), 0) FROM chat_members "
                  "WHERE chat_id = ? AND user_id != ?");
    query.addBindValue(chatId);
    query.addBindValue(userId);
    return query.exec() && query.next() ? query.value(0).toInt() : 0;
}

QList<int> ChatMemberTable::peerIdsOf(int userId)
{
    QList<int> result;
    QSqlQuery query(_db->getDatabase());
    query.prepare(R"(
        SELECT DISTINCT cm2.user_id
        FROM chat_members cm1
        JOIN chat_members cm2 ON cm2.chat_id = cm1.chat_id
        WHERE cm1.user_id = ? AND cm2.user_id != ?
    )");
    query.addBindValue(userId);
    query.addBindValue(userId);

    if (!query.exec()) {
        qWarning() << "peerIdsOf error:" << query.lastError().text();
        return result;
    }

    while (query.next())
        result.append(query.value(0).toInt());
    return result;
}
