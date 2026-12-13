#pragma once

#include <QDataStream>
#include <QtGlobal>

struct PresenceEntry
{
    qint32 userId = -1;
    bool online = false;
    qint64 lastSeen = 0;
};

inline QDataStream &operator<<(QDataStream &out, const PresenceEntry &e)
{
    return out << e.userId << e.online << e.lastSeen;
}

inline QDataStream &operator>>(QDataStream &in, PresenceEntry &e)
{
    return in >> e.userId >> e.online >> e.lastSeen;
}
