#pragma once

#include "../database/ChatMemberTable.hpp"
#include "../database/MessageTable.hpp"

#include <QList>
#include <QString>

class MessageTable;
class ChatTable;
class ChatService;

class MessageService
{
public:
    MessageService(MessageTable *messageTable,
                   ChatTable *chatTable,
                   ChatMemberTable *chatMemberTable,
                   ChatService *chatService);

    Message sendMessageToChat(int chatId, int senderId, const QString &content, int replyToId = -1);
    Message sendSystemMessage(int chatId, int actorId, const QString &text);
    QList<Message> getHistory(int chatId, int requesterId, int limit = 50, int offset = 0);
    QList<Message> getByIds(const QList<int> &ids, int userId);
    QList<Message> getPage(int chatId, int requesterId, int beforeId, int afterId, int limit);
    QList<Message> search(int userId, const QString &query, int chatId, int limit);
    bool markRead(int chatId, int userId, int upToId);
    int readUpTo(int chatId, int userId);

private:
    MessageTable *_messageTable;
    ChatTable *_chatTable;
    ChatMemberTable *_chatMemberTable;
    ChatService *_chatService;
};
