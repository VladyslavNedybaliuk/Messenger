#pragma once

#include "../database/UserTable.hpp"
#include "AvatarStorage.hpp"
#include "PresenceEntry.hpp"
#include "User.hpp"

#include <QList>

struct CurrentUser
{
    Q_GADGET
    Q_PROPERTY(int id MEMBER id)
    Q_PROPERTY(QString name MEMBER name)
    Q_PROPERTY(QString lastSeen MEMBER lastSeen)
    Q_PROPERTY(QUrl avatarUrl MEMBER avatarUrl)
    Q_PROPERTY(QString about MEMBER about)
    Q_PROPERTY(QString birthday MEMBER birthday)

public:
    int id = -1;
    QString name;
    QString lastSeen;
    QUrl avatarUrl;
    QString about;
    QString birthday;

    bool operator==(const CurrentUser &o) const
    {
        return id == o.id && name == o.name && lastSeen == o.lastSeen && avatarUrl == o.avatarUrl
               && about == o.about && birthday == o.birthday;
    }
};

class UserModel : public QObject
{
    Q_OBJECT
public:
    UserModel(UserTable *userTable, AvatarStorage *avatarStorage, QObject *parent = nullptr);

    void usersLoaded(const QList<User> &users);
    bool isOnline(int userId) const { return _online.contains(userId); }
    QString statusText(int userId) const;
    qint64 lastSeen(int userId) const;

public slots:
    void onSnapshot(const QList<PresenceEntry> &entries);
    void onPresenceInfo(const QList<PresenceEntry> &entries);
    void onPresenceChanged(int userId, bool online, qint64 lastSeen);
    void onProfileLoaded(const Profile &profile);

signals:
    void usersUpdated(QSet<int>);
    void requestUserAvatar(int);
    void presenceUpdated(const QSet<int> &userIds);
    void requestProfile(int userId);
    void profileUpdated(int userId);

private:
    QString birthdayText(const QString &iso) const;

private:
    UserTable *_userTable;
    AvatarStorage *_avatarStorage;

    QSet<int> _online;
    QHash<int, qint64> _lastSeen;
};
