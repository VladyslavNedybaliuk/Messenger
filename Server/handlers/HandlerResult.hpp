#pragma once

#include <QList>
#include <QVector>

#include "MessageTypes.hpp"

struct Response
{
    MessageType type;
    QByteArray payload;
};

struct PushMessage
{
    int userId;
    Response response;
};

struct HandlerResult
{
    QVector<Response> responses;
    QList<PushMessage> pushes;
    bool closeConnection = false;
    int authenticatedUserId = -1;
    bool loggedOut = false;
    QList<int> presenceRequest;
};
