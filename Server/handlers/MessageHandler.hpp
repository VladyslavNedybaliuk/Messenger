#pragma once

#include "../services/ChatService.hpp"
#include "../services/MessageService.hpp"
#include "../services/UserService.hpp"
#include "IHandler.hpp"

#include <QHash>

class MessageHandler : public IHandler
{
public:
    MessageHandler(ChatService *ChatService,
                   MessageService *messageService,
                   UserService *userService);

    HandlerResult handle(const QByteArray &payload, int currentUserId) override;

private:
    ChatService *_chatService;
    MessageService *_messageService;
    UserService *_userService;
    QHash<qint64, qint64> _lastTyping;
};
