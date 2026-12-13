#pragma once

#include "MessageTypes.hpp"

#include <QByteArray>
#include <QDataStream>
#include <QDebug>
#include <QIODevice>

enum class DeserializeResult { Ok, NeedMoreData, ProtocolError };

namespace MessageHelper {

inline QByteArray serialize(MessageType type, const QByteArray &payload)
{
    QByteArray frame;
    QDataStream out(&frame, QIODevice::WriteOnly);
    const quint32 length = static_cast<quint32>(sizeof(quint8) + payload.size());

    out << length;
    out << static_cast<quint8>(type);
    frame.append(payload);
    return frame;
}

inline DeserializeResult deserialize(QByteArray &buffer, MessageType &type, QByteArray &payload)
{
    constexpr qsizetype LENGTH_SIZE = sizeof(quint32);
    constexpr qsizetype TYPE_SIZE = sizeof(quint8);
    constexpr quint32 MAX_LENGTH = 1024 * 1024;

    if (buffer.size() < LENGTH_SIZE)
        return DeserializeResult::NeedMoreData;

    QDataStream in(buffer);

    quint32 length = 0;
    in >> length;

    if (length < TYPE_SIZE || length > MAX_LENGTH) {
        return DeserializeResult::ProtocolError;
    }

    if (buffer.size() < LENGTH_SIZE + static_cast<qsizetype>(length))
        return DeserializeResult::NeedMoreData;

    quint8 rawType = 0;
    in >> rawType;

    type = static_cast<MessageType>(rawType);
    payload = buffer.mid(LENGTH_SIZE + TYPE_SIZE, length - TYPE_SIZE);

    buffer.remove(0, LENGTH_SIZE + static_cast<qsizetype>(length));

    return DeserializeResult::Ok;
}
}
