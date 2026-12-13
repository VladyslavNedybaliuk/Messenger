#pragma once

#include "../models/Chat.hpp"
#include "../models/Message.hpp"
#include "../models/SessionModel.hpp"
#include "../network/Client.hpp"
#include "AvatarStorage.hpp"

#include <QUrl>

#include <QObject>

class ChatService : public QObject
{
    Q_OBJECT
signals:
    void errorOccurred(const QString &message);
    void chatsLoaded(const QList<Chat> &chats);
    void messagesLoaded(int chatId, const QList<Message> &messages);
    void messageSent(const Message &message);
    void messageReceived(const Message &message);

public:
    explicit ChatService(Client *client,
                         ChatModel *chatModel,
                         SessionModel *sessionModel,
                         AvatarStorage *avatarStorage,
                         QObject *parent = nullptr);

    void getChats();
    void createGroup(const QString &name, const QList<int> &memberIds);
    void requestMembers(int chatId);
    void addMember(int chatId, int userId);
    void removeMember(int chatId, int userId);
    void leaveChat(int chatId);
    void renameGroup(int chatId, const QString &name);
    void setGroupDescription(int chatId, const QString &text);
    void setMemberRole(int chatId, int userId, bool admin);
    void setGroupAvatar(int chatId, const QUrl &fileUrl);

private slots:
    void requestUserAvatar(int userId);
    void requestChatAvatar(int chatId);

private:
    Client *_client;
    ChatModel *_chatModel;
    SessionModel *_sessionModel;
    AvatarStorage *_avatarStorage;
};
