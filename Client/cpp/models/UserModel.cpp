#include "UserModel.hpp"

UserModel::UserModel(UserTable *userTable, AvatarStorage *avatarStorage, QObject *parent)
    : QObject(parent)
    , _userTable(userTable)
    , _avatarStorage(avatarStorage)
{}

void UserModel::usersLoaded(const QList<User> &users)
{
    _userTable->upsertMany(users);

    QSet<int> ids;
    for (const User &u : users)
        ids.insert(u.id);
    emit usersUpdated(ids);

    for (const User &u : users) {
        if (u.avatarVersion == 0)
            continue;
        if (_avatarStorage->exists(_avatarStorage->userPath(u.id, u.avatarVersion)))
            continue;
        requestUserAvatar(u.id);
    }
}

void UserModel::onSnapshot(const QList<PresenceEntry> &entries)
{
    const QSet<int> previous = _online;
    _online.clear();

    QSet<int> changed = previous;

    for (const PresenceEntry &e : entries) {
        changed.insert(e.userId);

        if (e.online)
            _online.insert(e.userId);
        else if (e.lastSeen > 0)
            _userTable->saveLastSeen(e.userId, e.lastSeen);
    }

    if (!changed.isEmpty())
        emit presenceUpdated(changed);
}

void UserModel::onPresenceInfo(const QList<PresenceEntry> &entries)
{
    QSet<int> changed;
    for (const PresenceEntry &e : entries) {
        changed.insert(e.userId);
        if (e.online)
            _online.insert(e.userId);
        else {
            _online.remove(e.userId);
            if (e.lastSeen > 0)
                _userTable->saveLastSeen(e.userId, e.lastSeen);
        }
    }

    if (!changed.isEmpty())
        emit presenceUpdated(changed);
}

qint64 UserModel::lastSeen(int userId) const
{
    const qint64 mem = _lastSeen.value(userId, 0);
    return mem > 0 ? mem : _userTable->lastSeen(userId);
}

QString UserModel::statusText(int userId) const
{
    if (isOnline(userId))
        return tr("online");

    const qint64 seen = _userTable->lastSeen(userId);
    if (seen <= 0)
        return tr("last seen a long time ago");

    const QDateTime time = QDateTime::fromSecsSinceEpoch(seen).toLocalTime();
    const QDate today = QDate::currentDate();

    if (time.date() == today)
        return tr("last seen today at %1").arg(time.toString("HH:mm"));
    if (time.date() == today.addDays(-1))
        return tr("last seen yesterday at %1").arg(time.toString("HH:mm"));

    return tr("last seen %1").arg(time.toString("d MMM, HH:mm"));
}

QString UserModel::birthdayText(const QString &iso) const
{
    const QDate d = QDate::fromString(iso, Qt::ISODate);
    return d.isValid() ? d.toString("d MMMM yyyy") : QString();
}

void UserModel::onPresenceChanged(int userId, bool online, qint64 lastSeen)
{
    if (online)
        _online.insert(userId);
    else {
        _online.remove(userId);
        _userTable->saveLastSeen(userId, lastSeen);
    }
    emit presenceUpdated({userId});
}

void UserModel::onProfileLoaded(const Profile &profile)
{
    if (profile.userId < 0)
        return;

    _userTable->saveProfile(profile);
    emit profileUpdated(profile.userId);
}
