#include "MessageService.hpp"
#include <QDebug>
#include "../database/ChatTable.hpp"
#include "ChatService.hpp"

MessageService::MessageService(MessageTable *messageTable,
                               ChatTable *chatTable,
                               ChatMemberTable *chatMemberTable,
                               ChatService *chatService)
    : _messageTable(messageTable)
    , _chatTable(chatTable)
    , _chatMemberTable(chatMemberTable)
    , _chatService(chatService)
{}

Message MessageService::sendMessageToChat(int chatId, int senderId, const QString &content, int replyToId)
{
    if (!_chatService->isMember(chatId, senderId)) {
        qDebug() << "sendMessageToChat error: sender" << senderId << "not in chat" << chatId;
        return {};
    }

    if (replyToId > 0) {
        const Message target = _messageTable->findById(replyToId);
        if (target.serverId == -1 || target.chatId != chatId) {
            qDebug() << "sendMessageToChat error: invalid reply target" << replyToId;
            return {};
        }
    }

    Message message = _messageTable->insert(chatId, senderId, content, replyToId);
    if (message.serverId == -1) {
        qDebug() << "sendMessageToChat error: insert failed";
        return {};
    }

    _chatTable->updateLastMessage(chatId, message.serverId);
    return message;
}

Message MessageService::sendSystemMessage(int chatId, int actorId, const QString &text)
{
    Message message = _messageTable->insert(chatId, actorId, text, -1, Message::Type::System);
    if (message.serverId == -1)
        return {};
    _chatTable->updateLastMessage(chatId, message.serverId);
    return message;
}

QList<Message> MessageService::getHistory(int chatId, int requesterId, int limit, int offset)
{
    if (!_chatService->isMember(chatId, requesterId)) {
        qDebug() << "getHistory error: user" << requesterId << "not in chat" << chatId;
        return {};
    }

    return _messageTable->findByChatId(chatId, limit, offset);
}

QList<Message> MessageService::getPage(int chatId, int requesterId, int beforeId, int afterId, int limit)
{
    if (!_chatService->isMember(chatId, requesterId))
        return {};
    return _messageTable->findPage(chatId, beforeId, afterId, qBound(1, limit, 100));
}

QList<Message> MessageService::search(int userId, const QString &query, int chatId, int limit)
{
    QList<int> chatIds;
    if (chatId >= 0) {
        if (!_chatService->isMember(chatId, userId))
            return {};
        chatIds.append(chatId);
    } else {
        for (const Chat &c : _chatTable->findByUserId(userId))
            chatIds.append(c.id);
    }
    return _messageTable->search(chatIds, query, limit);
}

bool MessageService::markRead(int chatId, int userId, int upToId)
{
    if (!_chatService->isMember(chatId, userId))
        return false;
    const Chat chat = _chatTable->findById(chatId);
    const int clamped = qMin(upToId, chat.lastMessageId);
    if (clamped <= 0 || clamped <= _chatMemberTable->lastRead(chatId, userId))
        return false;
    return _chatMemberTable->updateLastRead(chatId, userId, clamped);
}

int MessageService::readUpTo(int chatId, int userId)
{
    return _chatMemberTable->readUpToByOthers(chatId, userId);
}

QList<Message> MessageService::getByIds(const QList<int> &ids, int userId)
{
    QList<Message> result;
    for (const Message &m : _messageTable->findByIds(ids)) {
        if (_chatMemberTable->isMember(m.chatId, userId))
            result.append(m);
    }
    return result;
}
