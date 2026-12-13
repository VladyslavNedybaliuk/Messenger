#pragma once

#include "../viewmodels/ErrorViewModel.hpp"

#include <QByteArray>

class IHandler
{
public:
    IHandler() = default;
    IHandler(ErrorViewModel *errorService)
        : _errorService(errorService)
    {}

    virtual void handle(const QByteArray &payload) = 0;

    virtual ~IHandler() = default;

protected:
    ErrorViewModel *_errorService;
};
