#pragma once

#include "../database/UserTable.hpp"
#include "AvatarStorage.hpp"

#include <QList>
#include <QString>

class UserTable;

class UserService
{
public:
    explicit UserService(UserTable *userTable, AvatarStorage *avatarStorage);

    QList<User> search(const QString &query, int excludeUserId, int limit = 20);
    User getById(int userId);
    QList<User> getByIds(QList<int> ids);
    qint64 setAvatar(qint64 userId, const QByteArray &byte);
    QByteArray getAvatar(int userId);
    qint64 getAvatarVersion(int userId);
    bool updateLastSeen(int userId, qint64 now);
    Profile getProfile(int targetId);
    bool updateProfile(int userId, const QString &birthday, const QString &about);
    QHash<int, qint64> lastSeenByIds(const QList<int> &ids);

private:
    UserTable *_userTable;
    AvatarStorage *_avatarStorage;
};
