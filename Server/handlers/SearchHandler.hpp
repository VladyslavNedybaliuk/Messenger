#pragma once

#include "../services/ChatService.hpp"
#include "../services/UserService.hpp"
#include "IHandler.hpp"

class SearchHandler : public IHandler
{
public:
    SearchHandler(ChatService *chatService, UserService *userService);

    HandlerResult handle(const QByteArray &payload, int currentUserId) override;

private:
    ChatService *_chatService;
    UserService *_userService;
};
