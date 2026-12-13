#pragma once

#include "../database/DatabaseManager.hpp"
#include "Profile.hpp"
#include "User.hpp"

class UserTable
{
public:
    explicit UserTable(DatabaseManager *db);

    bool exists(const QString &login);
    bool create(const QString &login,
                const QByteArray &passwordHash,
                const QByteArray &salt,
                int hashAlgo,
                const QString &name);
    bool updatePassword(int userId, const QByteArray &passwordHash, const QByteArray &salt, int hashAlgo);
    bool saveToken(int userId, const QString &token);

    User findByLogin(const QString &login);
    User findByToken(const QString &token);
    User findById(int userId);
    QList<User> findByIds(const QList<int> &ids);
    QList<User> search(const QString &query, int excludeUserId, int limit = 20);
    QHash<int, qint64> lastSeenByIds(const QList<int> &ids);

    Profile getProfile(int userId);
    qint64 getAvatarVersion(int userId);

    bool updateProfile(int userId, const QString &birthday, const QString &about);
    bool updateAvatar(int userId, const QString &fileName);
    bool updateLastSeen(int userId, qint64 now);

private:
    qint64 bumpAvatarVersion(int userId);

private:
    DatabaseManager *_db;
};
