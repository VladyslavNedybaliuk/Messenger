#include "DatabaseManager.hpp"

#include <QDebug>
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

    QSqlQuery pragma(db);
    pragma.exec("PRAGMA foreign_keys=ON");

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
            id              INTEGER PRIMARY KEY AUTOINCREMENT,
            login           TEXT UNIQUE NOT NULL,
            password        BLOB NOT NULL,
            name            TEXT NOT NULL,
            birthday        TEXT,
            about           TEXT NOT NULL DEFAULT '',
            avatar          TEXT,
            avatar_version  INTEGER NOT NULL DEFAULT 0,
            token           TEXT,
            last_seen       INTEGER NOT NULL DEFAULT 0,
            salt            BLOB,
            hash_algo       INTEGER NOT NULL DEFAULT 1
        ))",

        R"(CREATE TABLE IF NOT EXISTS chats (
            id               INTEGER PRIMARY KEY AUTOINCREMENT,
            type             INTEGER NOT NULL CHECK(type IN (0, 1)),
            name             TEXT,
            owner_id         INTEGER REFERENCES users(id),
            last_message_id  INTEGER,
            avatar_version   INTEGER NOT NULL DEFAULT 0,
            description      TEXT NOT NULL DEFAULT '',
            created_at       INTEGER NOT NULL DEFAULT (CAST(strftime('%s','now') AS INTEGER))
        ))",

        R"(CREATE TABLE IF NOT EXISTS chat_members (
            chat_id               INTEGER NOT NULL REFERENCES chats(id) ON DELETE CASCADE,
            user_id               INTEGER NOT NULL REFERENCES users(id) ON DELETE CASCADE,
            role                  TEXT DEFAULT 'member',
            custom_name           TEXT,
            joined_at             INTEGER NOT NULL DEFAULT (CAST(strftime('%s','now') AS INTEGER)),
            last_read_message_id  INTEGER NOT NULL DEFAULT 0,
            PRIMARY KEY (chat_id, user_id)
        ))",

        R"(CREATE TABLE IF NOT EXISTS messages (
            id          INTEGER PRIMARY KEY AUTOINCREMENT,
            chat_id     INTEGER NOT NULL REFERENCES chats(id) ON DELETE CASCADE,
            sender_id   INTEGER NOT NULL REFERENCES users(id),
            content     TEXT NOT NULL,
            type        INTEGER NOT NULL DEFAULT 0,
            reply_to_id INTEGER REFERENCES messages(id),
            edited_at   INTEGER,
            deleted_at  INTEGER,
            created_at  INTEGER NOT NULL DEFAULT (CAST(strftime('%s','now') AS INTEGER))
        ))",

        R"(CREATE INDEX IF NOT EXISTS idx_messages_chat_id
           ON messages(chat_id, id DESC))"};

    for (const QString &sql : statements) {
        if (!query.exec(sql)) {
            qWarning() << "Init error:" << query.lastError().text() << "\nSQL:" << sql;
            return false;
        }
    }

    return ensureColumn("users", "salt", "BLOB")
           && ensureColumn("users", "hash_algo", "INTEGER NOT NULL DEFAULT 0")
           && ensureColumn("chat_members", "custom_name", "TEXT")
           && ensureColumn("chats", "description", "TEXT NOT NULL DEFAULT ''");
}

bool DatabaseManager::ensureColumn(const QString &table, const QString &column, const QString &ddl)
{
    QSqlQuery info(db);
    if (!info.exec(QString("PRAGMA table_info(%1)").arg(table))) {
        qWarning() << "Migration: table_info failed:" << info.lastError().text();
        return false;
    }
    while (info.next())
        if (info.value(1).toString() == column)
            return true;

    QSqlQuery alter(db);
    if (!alter.exec(QString("ALTER TABLE %1 ADD COLUMN %2 %3").arg(table, column, ddl))) {
        qWarning() << "Migration: add column failed:" << alter.lastError().text();
        return false;
    }
    qInfo() << "Migration: added column" << table << column;
    return true;
}
