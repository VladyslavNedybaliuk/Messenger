#pragma once

#include "../services/AuthService.hpp"
#include "IHandler.hpp"

class RegisterHandler : public IHandler
{
public:
    RegisterHandler(AuthService *authService);

    bool requiresAuth() const override { return false; }
    HandlerResult handle(const QByteArray &payload, int userId) override;

private:
    AuthService *_authService;
};
