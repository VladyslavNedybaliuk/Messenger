#include "DatabaseManager.hpp"

#include <QDebug>
#include <QList>
#include <array>
#include <QSqlError>
#include <QSqlQuery>

DatabaseManager::DatabaseManager(const QString &path)
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(path);

    if (!db.open()) {
        qWarning() << "Database: connection failed:" << db.lastError().text();
        return;
    }
    qDebug() << "Database: connection ok";

    if (!initTables())
        qWarning() << "Database: init failed";
}

QSqlDatabase &DatabaseManager::getDatabase()
{
    return db;
}

bool DatabaseManager::initTables()
{
    QSqlQuery query(db);

    const QStringList statements = {
        R"(CREATE TABLE IF NOT EXISTS users (
            id              INTEGER PRIMARY KEY,
            login           TEXT,
            name            TEXT NOT NULL DEFAULT '',
            birthday        TEXT,                      
            about           TEXT NOT NULL DEFAULT '',
            avatar_version  INTEGER NOT NULL DEFAULT 0
        ))",

        R"(CREATE TABLE IF NOT EXISTS chats (
            id               INTEGER PRIMARY KEY,
            type             INTEGER NOT NULL CHECK(type IN (0, 1)),
            name             TEXT,
            peer_id          INTEGER,
            owner_id         INTEGER,
            last_message_id  INTEGER NOT NULL DEFAULT 0,
            unread_count     INTEGER NOT NULL DEFAULT 0,
            avatar_version   INTEGER NOT NULL DEFAULT 0,
            pinned           INTEGER NOT NULL DEFAULT 0
        ))",

        R"(CREATE TABLE IF NOT EXISTS messages (
            local_id    INTEGER PRIMARY KEY AUTOINCREMENT,
            server_id   INTEGER,
            chat_id     INTEGER NOT NULL,
            sender_id   INTEGER NOT NULL,
            content     TEXT NOT NULL,
            type        INTEGER NOT NULL DEFAULT 0,
            timestamp   INTEGER NOT NULL DEFAULT 0,
            edited_at   INTEGER,
            status      INTEGER NOT NULL DEFAULT 0,
            reply_to    INTEGER
        ))",
        R"(CREATE TABLE IF NOT EXISTS presence (
            user_id    INTEGER PRIMARY KEY,
            last_seen  INTEGER NOT NULL DEFAULT 0
        ))",

        R"(CREATE UNIQUE INDEX IF NOT EXISTS idx_messages_server
           ON messages(chat_id, server_id) WHERE server_id IS NOT NULL)",

        R"(CREATE INDEX IF NOT EXISTS idx_messages_chat_time
           ON messages(chat_id, timestamp DESC, local_id DESC))"};

    if (!db.transaction()) {
        qWarning() << "Begin transaction failed:" << db.lastError().text();
        return false;
    }

    for (const QString &sql : statements) {
        if (!query.exec(sql)) {
            qWarning() << "Init error:" << query.lastError().text() << "\nSQL:" << sql;
            db.rollback();
            return false;
        }
    }

    const auto hasColumn = [&query](const QString &table, const QString &column) {
        if (!query.exec("PRAGMA table_info(" + table + ")"))
            return false;
        while (query.next())
            if (query.value(1).toString() == column)
                return true;
        return false;
    };

    const QList<std::array<QString, 3>> migrations = {
        {"chats", "pinned", "ALTER TABLE chats ADD COLUMN pinned INTEGER NOT NULL DEFAULT 0"},
        {"messages", "reply_to", "ALTER TABLE messages ADD COLUMN reply_to INTEGER"}};
    for (const auto &m : migrations) {
        if (hasColumn(m[0], m[1]))
            continue;
        if (!query.exec(m[2])) {
            qWarning() << "Migration error:" << query.lastError().text();
            db.rollback();
            return false;
        }
    }

    return db.commit();
}

void DatabaseManager::clearAll()
{
    QSqlQuery q(db);

    if (!db.transaction()) {
        qWarning() << "Clear DB: begin failed:" << db.lastError().text();
        return;
    }

    q.exec("DELETE FROM messages");
    q.exec("DELETE FROM chats");
    q.exec("DELETE FROM users");
    q.exec("DELETE FROM sqlite_sequence WHERE name = 'messages'");
    q.exec("DELETE FROM presence");

    if (!db.commit()) {
        qWarning() << "Clear DB error:" << db.lastError().text();
        db.rollback();
    }
}
