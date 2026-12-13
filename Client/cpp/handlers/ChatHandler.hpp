#pragma once

#include "../models/ChatModel.hpp"
#include "../models/SearchModel.hpp"
#include "../models/SessionModel.hpp"
#include "../models/UserModel.hpp"
#include "AvatarStorage.hpp"
#include "IHandler.hpp"

class ChatHandler : public IHandler
{
public:
    explicit ChatHandler(ErrorViewModel *errorService,
                         ChatModel *chatModel,
                         SearchModel *searchModel,
                         SessionModel *sessionModel,
                         UserModel *userModel,
                         AvatarStorage *avatarStorage);
    void handle(const QByteArray &payload) override;

private:
    ChatModel *_chatModel;
    SearchModel *_searchModel;
    SessionModel *_sessionModel;
    UserModel *_userModel;
    AvatarStorage *_avatarStorage;
};
