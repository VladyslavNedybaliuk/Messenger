#pragma once

#include <QDataStream>
#include <QString>

struct Profile
{
    int userId = -1;
    QString birthday;
    QString about;
};

inline QDataStream &operator<<(QDataStream &out, const Profile &p)
{
    return out << p.userId << p.birthday << p.about;
}
inline QDataStream &operator>>(QDataStream &in, Profile &p)
{
    return in >> p.userId >> p.birthday >> p.about;
}
