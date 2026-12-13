#include "UserService.hpp"

#include <QDebug>
#include <QDir>
#include <QFile>
#include <QSaveFile>
#include <QStandardPaths>

UserService::UserService(UserTable *userTable, AvatarStorage *avatarStorage)
    : _userTable(userTable)
    , _avatarStorage(avatarStorage)
{}

QList<User> UserService::search(const QString &query, int excludeUserId, int limit)
{
    return _userTable->search(query, excludeUserId, limit);
}

User UserService::getById(int userId)
{
    return _userTable->findById(userId);
}

QList<User> UserService::getByIds(QList<int> ids)
{
    return _userTable->findByIds(ids);
}

qint64 UserService::setAvatar(qint64 userId, const QByteArray &bytes)
{
    constexpr int kMaxSize = 512 * 1024;
    if (bytes.size() < 4 || bytes.size() > kMaxSize)
        return 0;
    if (static_cast<uchar>(bytes[0]) != 0xFF || static_cast<uchar>(bytes[1]) != 0xD8
        || static_cast<uchar>(bytes[2]) != 0xFF)
        return 0;

    if (!_avatarStorage->save(_avatarStorage->userPath(userId), bytes))
        return 0;

    if (!_userTable->updateAvatar(userId, QString::number(userId) + ".jpg"))
        return 0;

    return _userTable->getAvatarVersion(userId);
}

bool UserService::updateLastSeen(int userId, qint64 now)
{
    return _userTable->updateLastSeen(userId, now);
}

QByteArray UserService::getAvatar(int userId)
{
    return _avatarStorage->read(_avatarStorage->userPath(userId));
}

qint64 UserService::getAvatarVersion(int userId)
{
    return _userTable->getAvatarVersion(userId);
}

Profile UserService::getProfile(int targetId)
{
    return _userTable->getProfile(targetId);
}

bool UserService::updateProfile(int userId, const QString &birthday, const QString &about)
{
    if (about.size() > 200)
        return false;

    if (!birthday.isEmpty()) {
        const QDate d = QDate::fromString(birthday, Qt::ISODate);
        if (!d.isValid() || d > QDate::currentDate() || d.year() < 1900)
            return false;
    }
    return _userTable->updateProfile(userId, birthday.trimmed(), about.trimmed());
}

QHash<int, qint64> UserService::lastSeenByIds(const QList<int> &ids)
{
    return _userTable->lastSeenByIds(ids);
}
