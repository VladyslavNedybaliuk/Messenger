#pragma once

#include <QDataStream>
#include <QDateTime>
#include <QString>

struct Message
{
    enum class Status : quint8 { Sending = 0, Sent = 1, Failed = 2 };
    enum class Type : quint8 { Text = 0, System = 1 };

    int localId = -1;
    int serverId = -1;
    int chatId = -1;
    int senderId = -1;
    QString content;
    Type type = Type::Text;
    qint64 createdAt = 0;
    qint64 editedAt = 0;
    int replyToId = -1;
    Status status = Status::Sent;

    bool isConfirmed() const { return serverId >= 0; }
};

inline QDataStream &operator<<(QDataStream &out, const Message &message)
{
    return out << message.serverId << message.localId << message.chatId << message.senderId
               << message.content << message.type << message.createdAt << message.editedAt
               << message.replyToId;
}

inline QDataStream &operator>>(QDataStream &in, Message &message)
{
    in >> message.serverId >> message.localId >> message.chatId >> message.senderId
        >> message.content >> message.type >> message.createdAt >> message.editedAt
        >> message.replyToId;

    message.status = Message::Status::Sent;
    return in;
}
