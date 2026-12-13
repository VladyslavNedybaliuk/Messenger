#pragma once

#include <QByteArray>

#include "HandlerResult.hpp"

class IHandler
{
public:
    virtual HandlerResult handle(const QByteArray &payload, int currentUserId) = 0;
    virtual bool requiresAuth() const { return true; }

    virtual ~IHandler() = default;
};
