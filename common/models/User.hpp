#pragma once

#include <QByteArray>
#include <QDataStream>
#include <QDateTime>
#include <QString>

struct User
{
    User() = default;
    User(int id, QString login, QString name)
        : id(id)
        , login(std::move(login))
        , name(std::move(name))
    {}

    int id = -1;
    QString login;
    QString name;
    qint64 avatarVersion = 0;
    qint64 lastSeen = 0;
    QByteArray passwordHash;
    QByteArray salt;
    int hashAlgo = 0;
};

inline QDataStream &operator<<(QDataStream &out, const User &user)
{
    return out << user.id << user.login << user.name << user.avatarVersion << user.lastSeen;
}

inline QDataStream &operator>>(QDataStream &in, User &user)
{
    return in >> user.id >> user.login >> user.name >> user.avatarVersion >> user.lastSeen;
}
