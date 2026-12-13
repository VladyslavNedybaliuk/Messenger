#include "UserTable.hpp"
#include "DatabaseManager.hpp"
#include "PresenceEntry.hpp"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

UserTable::UserTable(DatabaseManager *db)
    : _db(db)
{}

bool UserTable::upsert(const User &user)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare(R"(
        INSERT INTO users (id, login, name, avatar_version)
        VALUES (?, ?, ?, ?)
        ON CONFLICT(id) DO UPDATE SET
            login          = COALESCE(NULLIF(excluded.login, ''), login),
            name           = excluded.name,
            avatar_version = excluded.avatar_version
    )");
    query.addBindValue(user.id);
    query.addBindValue(user.login);
    query.addBindValue(user.name);
    query.addBindValue(user.avatarVersion);

    if (!query.exec()) {
        qWarning() << "User upsert error:" << query.lastError().text();
        return false;
    }
    return true;
}

bool UserTable::upsertMany(const QList<User> &users)
{
    auto &db = _db->getDatabase();
    if (!db.transaction())
        return false;

    for (const User &u : users) {
        if (!upsert(u)) {
            db.rollback();
            return false;
        }
    }
    return db.commit();
}

std::optional<User> UserTable::findById(int userId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT id, login, name, avatar_version FROM users WHERE id = ?");
    query.addBindValue(userId);

    if (!query.exec() || !query.next())
        return std::nullopt;

    User user;
    user.id = query.value(0).toInt();
    user.login = query.value(1).toString();
    user.name = query.value(2).toString();
    user.avatarVersion = query.value(3).toLongLong();
    return user;
}

qint64 UserTable::avatarVersion(int userId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT avatar_version FROM users WHERE id = ?");
    query.addBindValue(userId);

    if (query.exec() && query.next())
        return query.value(0).toLongLong();
    return 0;
}

bool UserTable::saveProfile(const Profile &p)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE users SET birthday = ?, about = ? WHERE id = ?");
    query.addBindValue(p.birthday.isEmpty() ? QVariant() : QVariant(p.birthday));
    query.addBindValue(p.about);
    query.addBindValue(p.userId);

    if (!query.exec()) {
        qWarning() << "Save profile error:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

Profile UserTable::getProfile(int userId)
{
    Profile p;
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT birthday, about FROM users WHERE id = ?");
    query.addBindValue(userId);

    if (query.exec() && query.next()) {
        p.userId = userId;
        p.birthday = query.value(0).toString();
        p.about = query.value(1).toString();
    }
    return p;
}

bool UserTable::saveLastSeen(int userId, qint64 lastSeen)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("INSERT INTO presence (user_id, last_seen) VALUES (?, ?) "
                  "ON CONFLICT(user_id) DO UPDATE SET last_seen = excluded.last_seen");
    query.addBindValue(userId);
    query.addBindValue(lastSeen);

    if (!query.exec()) {
        qWarning() << "Save last_seen error:" << query.lastError().text();
        return false;
    }
    return true;
}

bool UserTable::saveLastSeenMany(const QList<PresenceEntry> &entries)
{
    auto &db = _db->getDatabase();
    if (!db.transaction())
        return false;

    for (const PresenceEntry &e : entries) {
        if (e.online || e.lastSeen <= 0)
            continue;
        if (!saveLastSeen(e.userId, e.lastSeen)) {
            db.rollback();
            return false;
        }
    }
    return db.commit();
}

qint64 UserTable::lastSeen(int userId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT last_seen FROM presence WHERE user_id = ?");
    query.addBindValue(userId);

    if (query.exec() && query.next())
        return query.value(0).toLongLong();
    return 0;
}
