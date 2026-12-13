#include "UserTable.hpp"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

UserTable::UserTable(DatabaseManager *db)
    : _db(db)
{}

bool UserTable::exists(const QString &login)
{
    QSqlQuery query(_db->getDatabase());

    query.prepare("SELECT 1 FROM users WHERE login = ?");
    query.addBindValue(login);

    if (!query.exec()) {
        qDebug() << "User exists error:" << query.lastError().text();
        return false;
    }

    return query.next();
}

bool UserTable::create(const QString &login,
                       const QByteArray &passwordHash,
                       const QByteArray &salt,
                       int hashAlgo,
                       const QString &name)
{
    QSqlQuery query(_db->getDatabase());

    query.prepare("INSERT INTO users (login, password, salt, hash_algo, name) "
                  "VALUES (?, ?, ?, ?, ?)");
    query.addBindValue(login);
    query.addBindValue(passwordHash);
    query.addBindValue(salt);
    query.addBindValue(hashAlgo);
    query.addBindValue(name);

    if (!query.exec()) {
        qDebug() << "User create error:" << query.lastError().text();
        return false;
    }

    return true;
}

bool UserTable::updatePassword(int userId,
                               const QByteArray &passwordHash,
                               const QByteArray &salt,
                               int hashAlgo)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE users SET password = ?, salt = ?, hash_algo = ? WHERE id = ?");
    query.addBindValue(passwordHash);
    query.addBindValue(salt);
    query.addBindValue(hashAlgo);
    query.addBindValue(userId);

    if (!query.exec()) {
        qDebug() << "Update password error:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

User UserTable::findByLogin(const QString &login)
{
    QSqlQuery query(_db->getDatabase());

    query.prepare("SELECT id, login, password, salt, hash_algo FROM users WHERE login = ?");
    query.addBindValue(login);

    User user{-1, "", ""};

    if (!query.exec()) {
        qDebug() << "Find user error:" << query.lastError().text();
        return user;
    }

    if (query.next()) {
        user.id = query.value(0).toInt();
        user.login = query.value(1).toString();
        user.passwordHash = query.value(2).toByteArray();
        user.salt = query.value(3).toByteArray();
        user.hashAlgo = query.value(4).toInt();
    }

    return user;
}

bool UserTable::saveToken(int userId, const QString &token)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE users SET token = ? WHERE id = ?");
    query.addBindValue(token);
    query.addBindValue(userId);
    if (!query.exec()) {
        qDebug() << "Save token error:" << query.lastError().text();
        return false;
    }
    return true;
}

User UserTable::findByToken(const QString &token)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT id, login, password FROM users WHERE token = ?");
    query.addBindValue(token);
    User user{-1, "", ""};
    if (!query.exec()) {
        qDebug() << "Find by token error:" << query.lastError().text();
        return user;
    }
    if (query.next()) {
        user.id = query.value(0).toInt();
        user.login = query.value(1).toString();
        user.passwordHash = query.value(2).toByteArray();
    }
    return user;
}

User UserTable::findById(int userId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT id, login, name, avatar_version FROM users WHERE id = ?");
    query.addBindValue(userId);
    User user;
    if (!query.exec()) {
        qDebug() << "Find by id error:" << query.lastError().text();
        return user;
    }
    if (query.next()) {
        user.id = query.value(0).toInt();
        user.login = query.value(1).toString();
        user.name = query.value(2).toString();
        user.avatarVersion = query.value(3).toInt();
    }
    return user;
}

QList<User> UserTable::findByIds(const QList<int> &ids)
{
    QList<User> result;
    if (ids.isEmpty())
        return result;

    const QString placeholders = QStringList(ids.size(), "?").join(",");

    QSqlQuery query(_db->getDatabase());
    query.prepare(QString("SELECT id, login, name, avatar_version, last_seen "
                          "FROM users WHERE id IN (%1)")
                      .arg(placeholders));
    for (int id : ids)
        query.addBindValue(id);

    if (!query.exec()) {
        qDebug() << "Find by ids error:" << query.lastError().text();
        return result;
    }

    while (query.next()) {
        User user;
        user.id = query.value(0).toInt();
        user.login = query.value(1).toString();
        user.name = query.value(2).toString();
        user.avatarVersion = query.value(3).toLongLong();
        user.lastSeen = query.value(4).toLongLong();
        result.append(user);
    }
    return result;
}

QList<User> UserTable::search(const QString &query, int excludeUserId, int limit)
{
    QList<User> result;
    QSqlQuery sqlQuery(_db->getDatabase());
    sqlQuery.prepare(R"(
        SELECT id, login, name, avatar_version, last_seen
        FROM users
        WHERE id != ?
        ORDER BY name
    )");
    sqlQuery.addBindValue(excludeUserId);

    if (!sqlQuery.exec()) {
        qDebug() << "Search users error:" << sqlQuery.lastError().text();
        return result;
    }

    const QString needle = query.trimmed().toCaseFolded();
    if (needle.isEmpty() || limit <= 0)
        return result;

    while (sqlQuery.next()) {
        User user;
        user.id = sqlQuery.value(0).toInt();
        user.login = sqlQuery.value(1).toString();
        user.name = sqlQuery.value(2).toString();
        user.avatarVersion = sqlQuery.value(3).toLongLong();
        user.lastSeen = sqlQuery.value(4).toLongLong();

        if (user.login.toCaseFolded().contains(needle)
            || user.name.toCaseFolded().contains(needle)) {
            result.append(user);
            if (result.size() >= limit)
                break;
        }
    }
    return result;
}

bool UserTable::updateAvatar(int userId, const QString &fileName)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE users "
                  "SET avatar = ?, avatar_version = avatar_version + 1 "
                  "WHERE id = ?");
    query.addBindValue(fileName);
    query.addBindValue(userId);

    if (!query.exec()) {
        qDebug() << "Update avatar error:" << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

qint64 UserTable::getAvatarVersion(int userId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT avatar_version FROM users WHERE id = ?");
    query.addBindValue(userId);

    if (!query.exec()) {
        qDebug() << "Get avatar version error:" << query.lastError().text();
        return 0;
    }

    if (query.next())
        return query.value(0).toLongLong();

    return 0;
}

bool UserTable::updateLastSeen(int userId, qint64 now)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE users SET last_seen = ? WHERE id = ?");
    query.addBindValue(now);
    query.addBindValue(userId);

    if (!query.exec()) {
        qDebug() << "Update LastSeen error:" << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

Profile UserTable::getProfile(int userId)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("SELECT birthday, about FROM users WHERE id = ?");
    query.addBindValue(userId);

    Profile p;
    if (query.exec() && query.next()) {
        p.userId = userId;
        p.birthday = query.value(0).toString();
        p.about = query.value(1).toString();
    }

    return p;
}

bool UserTable::updateProfile(int userId, const QString &birthday, const QString &about)
{
    QSqlQuery query(_db->getDatabase());
    query.prepare("UPDATE users SET birthday = ?, about = ? WHERE id = ?");
    query.addBindValue(birthday.isEmpty() ? QVariant() : QVariant(birthday));
    query.addBindValue(about);
    query.addBindValue(userId);
    return query.exec() && query.numRowsAffected() > 0;
}

QHash<int, qint64> UserTable::lastSeenByIds(const QList<int> &ids)
{
    QHash<int, qint64> result;
    if (ids.isEmpty())
        return result;

    const QString placeholders = QStringList(ids.size(), "?").join(",");

    QSqlQuery query(_db->getDatabase());
    query.prepare(QString("SELECT id, last_seen FROM users WHERE id IN (%1)").arg(placeholders));
    for (int id : ids)
        query.addBindValue(id);

    if (!query.exec()) {
        qWarning() << "lastSeenByIds error:" << query.lastError().text();
        return result;
    }

    while (query.next())
        result.insert(query.value(0).toInt(), query.value(1).toLongLong());
    return result;
}
