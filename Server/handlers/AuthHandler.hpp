#pragma once

#include "../services/AuthService.hpp"
#include "../services/UserService.hpp"
#include "IHandler.hpp"

#include <QByteArray>

class AuthHandler : public IHandler
{
public:
    AuthHandler(AuthService *authService, UserService *userService);
    bool requiresAuth() const override { return false; }

    HandlerResult handle(const QByteArray &payload, int userId) override;

private:
    AuthService *_authService;
    UserService *_userService;
};
