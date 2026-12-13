#pragma once

#include "Chat.hpp"
#include "HandlerResult.hpp"
#include "User.hpp"

#include <QIODevice>
#include <QJsonDocument>
#include <QJsonObject>

class ResponseBuilder
{
public:
    template<typename... Args>
    static Response makeResponse(MessageType type, Action action, const Args &...args)
    {
        QByteArray payload;
        QDataStream out(&payload, QIODevice::WriteOnly);
        out << static_cast<quint8>(action);
        (out << ... << args);

        return {type, payload};
    }

    template<typename... Args>
    static HandlerResult success(MessageType type, Action action, const Args &...args)
    {
        QByteArray payload;
        QDataStream out(&payload, QIODevice::WriteOnly);
        out << static_cast<quint8>(action);
        (out << ... << args);

        HandlerResult result;
        result.responses.push_back({type, payload});

        return result;
    }

    template<typename T>
    static HandlerResult successList(MessageType type, Action action, const QList<T> &items)
    {
        QByteArray payload;
        QDataStream out(&payload, QIODevice::WriteOnly);
        out << static_cast<quint8>(action) << items;

        HandlerResult result;
        result.responses.push_back({type, payload});
        return result;
    }

    static HandlerResult error(MessageType type, const QString &message)
    {
        QByteArray payload;
        QDataStream out(&payload, QIODevice::WriteOnly);
        out << Action::Error << message;

        HandlerResult result;
        result.responses.push_back({type, payload});
        return result;
    }
};
