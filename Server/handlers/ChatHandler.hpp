#pragma once

#include <QByteArray>

#include "../services/ChatService.hpp"
#include "../services/MessageService.hpp"
#include "../services/UserService.hpp"
#include "IHandler.hpp"

class ChatHandler : public IHandler
{
public:
    ChatHandler(ChatService *chatService, UserService *userService, MessageService *messageService);

    HandlerResult handle(const QByteArray &payload, int userId) override;

private:
    ChatService *_chatService;
    UserService *_userService;
    MessageService *_messageService;

    void announce(HandlerResult &result, int chatId, int actorId, const QString &text, const QList<int> &recipients);
};
