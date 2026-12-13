#pragma once

#include "DatabaseManager.hpp"
#include "PresenceEntry.hpp"
#include "Profile.hpp"
#include "User.hpp"

#include <QList>
#include <optional>

class UserTable
{
public:
    explicit UserTable(DatabaseManager *db);

    bool upsert(const User &user);
    bool upsertMany(const QList<User> &users);
    std::optional<User> findById(int userId);
    qint64 avatarVersion(int userId);

    bool saveProfile(const Profile &p);
    Profile getProfile(int userId);

    bool saveLastSeen(int userId, qint64 lastSeen);
    bool saveLastSeenMany(const QList<PresenceEntry> &entries);
    qint64 lastSeen(int userId);

private:
    DatabaseManager *_db;
};
