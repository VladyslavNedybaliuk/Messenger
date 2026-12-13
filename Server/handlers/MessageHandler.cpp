#include "MessageHandler.hpp"
#include "ResponseBuilder.hpp"

#include <QDateTime>
#include <QDebug>

namespace {
constexpr qsizetype kMaxMessageLength = 4000;
constexpr qint64 kTypingIntervalMs = 1000;
}

MessageHandler::MessageHandler(ChatService *ChatService,
                               MessageService *messageService,
                               UserService *userService)
    : _chatService(ChatService)
    , _messageService(messageService)
    , _userService(userService)
{}

HandlerResult MessageHandler::handle(const QByteArray &payload, int userId)
{
    QDataStream in(payload);

    quint8 rawAction;
    in >> rawAction;

    Action action = static_cast<Action>(rawAction);
    HandlerResult result;
    switch (action) {
    case Action::GetChatMessages: {
        qDebug() << "GetChatMessages";

        int chatId;
        in >> chatId;

        if (in.atEnd()) {
            QList<Message> messages = _messageService->getHistory(chatId, userId);
            return ResponseBuilder::success(MessageType::Message, Action::MessagesLoaded, messages);
        }

        int beforeId = 0, afterId = 0, limit = 50;
        in >> beforeId >> afterId >> limit;
        const int kind = afterId > 0 ? 2 : (beforeId > 0 ? 1 : 0);

        const QList<Message> page = _messageService->getPage(chatId, userId, beforeId, afterId, limit);
        return ResponseBuilder::success(MessageType::Message,
                                        Action::MessagesPage,
                                        chatId,
                                        kind,
                                        qBound(1, limit, 100),
                                        page);
    }
    case Action::MarkRead: {
        int chatId = -1, upToId = 0;
        in >> chatId >> upToId;
        if (_messageService->markRead(chatId, userId, upToId)) {
            for (int memberId : _chatService->memberIds(chatId))
                if (memberId != userId)
                    result.pushes.push_back(
                        {memberId,
                         ResponseBuilder::makeResponse(MessageType::Message,
                                                       Action::ChatRead,
                                                       chatId,
                                                       _messageService->readUpTo(chatId, memberId))});
        }
        return result;
    }
    case Action::Typing: {
        int chatId = -1;
        in >> chatId;

        const QList<int> members = _chatService->memberIds(chatId);
        if (!members.contains(userId))
            return result;

        const qint64 key = (qint64(chatId) << 32) | quint32(userId);
        const qint64 now = QDateTime::currentMSecsSinceEpoch();
        if (now - _lastTyping.value(key, 0) < kTypingIntervalMs)
            return result;
        _lastTyping.insert(key, now);

        const Response typing = ResponseBuilder::makeResponse(MessageType::Message,
                                                              Action::UserTyping,
                                                              chatId,
                                                              userId);
        for (int memberId : members)
            if (memberId != userId)
                result.pushes.push_back({memberId, typing});
        return result;
    }
    case Action::SearchMessages: {
        QString query;
        int chatId = -1;
        in >> query >> chatId;

        query = query.trimmed();
        if (query.isEmpty() || query.size() > 100)
            return ResponseBuilder::error(MessageType::Message, "Invalid search query");

        const QList<Message> found = _messageService->search(userId, query, chatId, 50);
        return ResponseBuilder::success(MessageType::Message, Action::MessagesFound, query, found);
    }
    case Action::GetMessages: {
        qDebug() << "GetMessages";

        QList<int> ids;
        in >> ids;

        const QSet<int> unique(ids.begin(), ids.end());
        if (unique.isEmpty() || unique.size() > 200)
            return ResponseBuilder::error(MessageType::Message, "Invalid ids count");

        const QList<Message> messages = _messageService->getByIds(unique.values(), userId);

        return ResponseBuilder::success(MessageType::Message, Action::MessagesLoaded, messages);
    }
    case Action::SendMessageToChat: {
        Message incomingMsg;

        in >> incomingMsg;

        if (incomingMsg.content.isEmpty() || incomingMsg.content.size() > kMaxMessageLength)
            return ResponseBuilder::error(MessageType::Message, "Failed to send message");

        Message message = _messageService->sendMessageToChat(incomingMsg.chatId,
                                                             userId,
                                                             incomingMsg.content,
                                                             incomingMsg.replyToId);

        if (message.serverId == -1)
            return ResponseBuilder::error(MessageType::Message, "Failed to send message");

        const Response push = ResponseBuilder::makeResponse(MessageType::Message,
                                                            Action::NewMessage,
                                                            message);
        for (int memberId : _chatService->memberIds(incomingMsg.chatId))
            if (memberId != userId)
                result.pushes.push_back({memberId, push});

        message.localId = incomingMsg.localId;
        result.responses.push_back(
            ResponseBuilder::makeResponse(MessageType::Message, Action::MessageSent, message));

        return result;
    }
    case Action::SendMessageToUser: {
        int receiverUserId;
        Message incomingMsg;
        in >> receiverUserId >> incomingMsg;
        qDebug() << "SendMessageToUser" << receiverUserId;

        if (incomingMsg.content.isEmpty() || incomingMsg.content.size() > kMaxMessageLength)
            return ResponseBuilder::error(MessageType::Message, "Failed to send message");

        User receiver = _userService->getById(receiverUserId);
        if (receiver.id == -1)
            return ResponseBuilder::error(MessageType::Chat, "User Not Founded");

        Chat chat = _chatService->findOrCreateDirectChat(receiverUserId, userId);
        if (chat.id == -1)
            return ResponseBuilder::error(MessageType::Chat, "Failed to create chat");

        Message message = _messageService->sendMessageToChat(chat.id, userId, incomingMsg.content);
        if (message.serverId == -1) {
            return ResponseBuilder::error(MessageType::Message, "Failed to send message");
        }

        User sender = _userService->getById(userId);
        Chat chatForReceiver = chat;
        chatForReceiver.peerId = userId;

        result.pushes.push_back({receiverUserId,
                                 ResponseBuilder::makeResponse(MessageType::Chat,
                                                               Action::ChatCreated,
                                                               chatForReceiver)});

        result.pushes.push_back(
            {receiverUserId,
             ResponseBuilder::makeResponse(MessageType::Message, Action::NewMessage, message)});

        Chat chatForSender = chat;
        chatForSender.peerId = receiver.id;

        result.responses.push_back(
            ResponseBuilder::makeResponse(MessageType::Chat, Action::ChatCreated, chatForSender));

        message.localId = incomingMsg.localId;
        result.responses.push_back(
            ResponseBuilder::makeResponse(MessageType::Message, Action::MessageSent, message));

        return result;
    }

    default:
        return ResponseBuilder::error(MessageType::Message, "Unknown action");
    }
    return result;

    return ResponseBuilder::error(MessageType::Message, "Unknown type message handler");
}
