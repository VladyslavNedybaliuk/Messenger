#include "HandlerRegistry.hpp"
#include "AuthHandler.hpp"
#include "ChatHandler.hpp"
#include "MessageHandler.hpp"
#include "RegisterHandler.hpp"
#include "SearchHandler.hpp"
#include "UserHandler.hpp"

HandlerRegistry::HandlerRegistry(AuthService *authService,
                                 UserService *userService,
                                 ChatService *chatService,
                                 MessageService *messageService)
{
    handlers[MessageType::Auth] = std::make_unique<AuthHandler>(authService, userService);
    handlers[MessageType::Register] = std::make_unique<RegisterHandler>(authService);
    handlers[MessageType::Chat] = std::make_unique<ChatHandler>(chatService, userService, messageService);
    handlers[MessageType::User] = std::make_unique<UserHandler>(userService);
    handlers[MessageType::Search] = std::make_unique<SearchHandler>(chatService, userService);
    handlers[MessageType::Message] = std::make_unique<MessageHandler>(chatService,
                                                                      messageService,
                                                                      userService);
}

IHandler *HandlerRegistry::get(MessageType type) const
{
    auto it = handlers.find(type);

    if (it == handlers.end())
        return nullptr;

    return it->second.get();
}
