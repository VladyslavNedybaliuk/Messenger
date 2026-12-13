#pragma once

#include "../models/ChatModel.hpp"
#include "../models/MessageModel.hpp"
#include "../models/MessageSearchModel.hpp"
#include "../models/SearchModel.hpp"
#include "../models/SessionModel.hpp"
#include "AvatarStorage.hpp"
#include "IHandler.hpp"
#include "MessageTypes.hpp"

#include <unordered_map>

class HandlerRegistry
{
public:
public:
    HandlerRegistry(ErrorViewModel *errorViewModel,
                    SessionModel *sessionModel,
                    ChatModel *chatModel,
                    UserModel *userModel,
                    MessageModel *messageModel,
                    MessageSearchModel *messageSearchModel,
                    SearchModel *searchModel,
                    AvatarStorage *avatarStorage);

    IHandler *get(MessageType type) const;

private:
    std::unordered_map<MessageType, std::unique_ptr<IHandler>> handlers;
};
