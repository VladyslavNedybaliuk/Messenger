#pragma once

#include "../services/UserService.hpp"
#include "IHandler.hpp"

class UserHandler : public IHandler
{
public:
    UserHandler(UserService *userService);

    HandlerResult handle(const QByteArray &payload, int userId) override;

private:
    UserService *_userService;
};
