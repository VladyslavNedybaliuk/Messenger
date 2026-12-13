#pragma once

#include "../models/MessageModel.hpp"
#include "../models/MessageSearchModel.hpp"
#include "IHandler.hpp"

class MessageHandler : public IHandler
{
public:
    MessageHandler(MessageModel *messageModel, MessageSearchModel *searchModel, ChatModel *chatModel);
    void handle(const QByteArray &payload) override;

private:
    MessageModel *_messageModel;
    MessageSearchModel *_searchModel;
    ChatModel *_chatModel;
};
