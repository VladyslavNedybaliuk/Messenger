#pragma once

#include <QDataStream>
#include <QString>

struct Chat
{
    enum class Type : quint8 { Direct, Group };

    int id = -1;
    Type type = Type::Direct;
    QString name;
    int peerId = -1;
    int ownerId = -1;
    int lastMessageId = -1;
    qint64 avatarVersion = -1;
    int unreadCount = 0;
    int readUpTo = 0;
    bool pinned = false;
};

inline QDataStream &operator<<(QDataStream &out, const Chat &chat)
{
    return out << chat.id << chat.type << chat.name << chat.peerId << chat.ownerId
               << chat.lastMessageId << chat.avatarVersion << chat.unreadCount << chat.readUpTo;
}

inline QDataStream &operator>>(QDataStream &in, Chat &chat)
{
    return in >> chat.id >> chat.type >> chat.name >> chat.peerId >> chat.ownerId
           >> chat.lastMessageId >> chat.avatarVersion >> chat.unreadCount >> chat.readUpTo;
}
