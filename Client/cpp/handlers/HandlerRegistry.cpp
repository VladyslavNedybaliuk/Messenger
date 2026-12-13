#include "HandlerRegistry.hpp"
#include "../viewmodels/ErrorViewModel.hpp"
#include "AuthHandler.hpp"
#include "ChatHandler.hpp"
#include "MessageHandler.hpp"
#include "SearchHandler.hpp"
#include "UserHandler.hpp"

HandlerRegistry::HandlerRegistry(ErrorViewModel *errorViewModel,
                                 SessionModel *sessionModel,
                                 ChatModel *chatModel,
                                 UserModel *userModel,
                                 MessageModel *messageModel,
                                 MessageSearchModel *messageSearchModel,
                                 SearchModel *searchModel,
                                 AvatarStorage *avatarStorage)
{
    handlers[MessageType::Auth] = std::make_unique<AuthHandler>(errorViewModel, sessionModel);
    handlers[MessageType::Chat] = std::make_unique<ChatHandler>(errorViewModel,
                                                                chatModel,
                                                                searchModel,
                                                                sessionModel,
                                                                userModel,
                                                                avatarStorage);
    handlers[MessageType::Message] = std::make_unique<MessageHandler>(messageModel, messageSearchModel, chatModel);
    handlers[MessageType::Search] = std::make_unique<SearchHandler>(searchModel);
    handlers[MessageType::User] = std::make_unique<UserHandler>(errorViewModel,
                                                                sessionModel,
                                                                chatModel,
                                                                userModel,
                                                                searchModel,
                                                                avatarStorage);
}

IHandler *HandlerRegistry::get(MessageType type) const
{
    auto it = handlers.find(type);

    if (it == handlers.end())
        return nullptr;

    return it->second.get();
}
