#pragma once

#include "../models/ChatModel.hpp"
#include "../models/SearchModel.hpp"
#include "../models/SessionModel.hpp"
#include "../models/UserModel.hpp"
#include "IHandler.hpp"

#include <QByteArray>

class UserHandler : public IHandler
{
public:
    UserHandler(ErrorViewModel *errorViewModel,
                SessionModel *sessionModel,
                ChatModel *chatModel,
                UserModel *userModel,
                SearchModel *searchModel,
                AvatarStorage *avatarStorage);

    void handle(const QByteArray &payload) override;

private:
    SessionModel *_sessionModel;
    ChatModel *_chatModel;
    UserModel *_userModel;
    SearchModel *_searchModel;
    AvatarStorage *_avatarStorage;
};
