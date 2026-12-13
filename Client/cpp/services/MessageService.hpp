#pragma once

#include "../models/Message.hpp"
#include "../network/Client.hpp"
#include "../services/AuthService.hpp"

#include <QElapsedTimer>
#include <QList>
#include <QObject>

class MessageService : public QObject
{
    Q_OBJECT

public:
    explicit MessageService(Client *client,
                            ChatModel *chatModel,
                            MessageModel *messageModel,
                            QObject *parent = nullptr);

    void getChatMessages(int chatId);
    void sendMessage(const QString &text, int replyToId = -1);
    void jumpToMessage(int chatId, int messageId);
    void forwardMessage(int chatId, const QString &text);
    void searchMessages(const QString &query, int chatId);
    void notifyTyping();

signals:
    void messagesLoaded(int chatId, const QList<Message> &messages);
    void messageSent(const Message &message);
    void messageReceived(const Message &message);

private slots:
    void requestMessages(const QList<int> &ids);
    void requestPage(int chatId, int beforeId, int afterId, int limit);
    void sendMarkRead(int chatId, int upToId);

private:
    void sendMessageToChat(Message &message);
    void sendMessageToUser(int userId, const Message &message);

private:
    Client *_client;
    ChatModel *_chatModel;
    MessageModel *_messageModel;
    AuthService *_authService;
    QElapsedTimer _typingTimer;
    int _typingChat = -1;
};
