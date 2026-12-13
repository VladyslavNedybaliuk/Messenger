#include "ChatMemberTable.hpp"
#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include "DatabaseManager.hpp"

ChatMemberTable::ChatMemberTable(DatabaseManager *db)
    : _db(db)
{}

bool ChatMemberTable::add(int chatId, int userId, const QString &role)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("INSERT INTO chat_members (chat_id, user_id, role) VALUES (?, ?, ?)");
    query.addBindValue(chatId);
    query.addBindValue(userId);
    query.addBindValue(role);
    if (!query.exec()) {
        qDebug() << "Add chat member error:" << query.lastError().text();
        return false;
    }
    return true;
}

bool ChatMemberTable::isMember(int chatId, int userId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT 1 FROM chat_members WHERE chat_id = ? AND user_id = ?");
    query.addBindValue(chatId);
    query.addBindValue(userId);
    if (!query.exec()) {
        qDebug() << "Is member error:" << query.lastError().text();
        return false;
    }
    return query.next();
}

bool ChatMemberTable::remove(int chatId, int userId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("DELETE FROM chat_members WHERE chat_id = ? AND user_id = ?");
    query.addBindValue(chatId);
    query.addBindValue(userId);
    if (!query.exec()) {
        qDebug() << "Remove member error:" << query.lastError().text();
        return false;
    }
    return true;
}

bool ChatMemberTable::updateLastRead(int chatId, int userId, int messageId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare(
        "UPDATE chat_members SET last_read_message_id = ? WHERE chat_id = ? AND user_id = ?");
    query.addBindValue(messageId);
    query.addBindValue(chatId);
    query.addBindValue(userId);
    if (!query.exec()) {
        qDebug() << "Update last read error:" << query.lastError().text();
        return false;
    }
    return true;
}

bool ChatMemberTable::setCustomName(int chatId, int userId, const QString &name)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE chat_members SET custom_name = ? WHERE chat_id = ? AND user_id = ?");
    query.addBindValue(name.isEmpty() ? QVariant(QMetaType(QMetaType::QString)) : QVariant(name));
    query.addBindValue(chatId);
    query.addBindValue(userId);

    if (!query.exec()) {
        qDebug() << "Set custom name error:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}
