#pragma once

#include <unordered_map>

#include "../services/AuthService.hpp"
#include "../services/ChatService.hpp"
#include "../services/MessageService.hpp"
#include "../services/UserService.hpp"
#include "MessageTypes.hpp"

#include "IHandler.hpp"

class HandlerRegistry
{
public:
    HandlerRegistry(AuthService *authCtx,
                    UserService *userCtx,
                    ChatService *chatCtx,
                    MessageService *messageCtx);

    IHandler *get(MessageType type) const;

private:
    std::unordered_map<MessageType, std::unique_ptr<IHandler>> handlers;
};
