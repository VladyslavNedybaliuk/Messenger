#pragma once

#include "../models/SessionModel.hpp"
#include "IHandler.hpp"

#include <QByteArray>

class AuthHandler : public IHandler
{

public:
    AuthHandler(ErrorViewModel *errorViewModel, SessionModel *sessionModel);

    void handle(const QByteArray &payload) override;

private:
    SessionModel *_sessionModel;
};
