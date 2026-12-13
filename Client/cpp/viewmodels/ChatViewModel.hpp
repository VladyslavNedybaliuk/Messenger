#pragma once

#include "../models/ChatModel.hpp"
#include "../services/ChatService.hpp"
#include "../services/MessageService.hpp"

#include <QObject>
#include <QVariantMap>

class ChatViewModel : public QObject
{
    Q_OBJECT

    Q_PROPERTY(ChatModel *chats READ chats CONSTANT)
    Q_PROPERTY(CurrentChat currentChat READ currentChat NOTIFY currentChatChanged)
    Q_PROPERTY(QVariantList members READ members NOTIFY membersChanged)
    Q_PROPERTY(bool canManageMembers READ canManageMembers NOTIFY membersChanged)
    Q_PROPERTY(bool isGroupOwner READ isGroupOwner NOTIFY membersChanged)
    Q_PROPERTY(QString typingText READ typingText NOTIFY typingChanged)
    Q_PROPERTY(QString description READ description NOTIFY membersChanged)

public:
    explicit ChatViewModel(ChatModel *chatModel,
                           MessageModel *messageModel,
                           ChatService *chatService,
                           MessageService *messageService,
                           QObject *parent = nullptr);

    ChatModel *chats() const { return _chatModel; }
    CurrentChat currentChat() const { return _chatModel->currentChat(); }

    Q_INVOKABLE void openChatById(int chatId);
    Q_INVOKABLE void openDirectChat(int userId);
    Q_INVOKABLE void createGroup(const QString &name, const QList<int> &memberIds);
    Q_INVOKABLE void addMember(int userId);
    Q_INVOKABLE void removeMember(int userId);
    Q_INVOKABLE void leaveGroup(int chatId);
    Q_INVOKABLE void pinChat(int chatId, bool pinned);
    Q_INVOKABLE void renameGroup(int chatId, const QString &name);
    Q_INVOKABLE void setGroupAvatar(const QUrl &fileUrl);
    Q_INVOKABLE void setGroupDescription(const QString &text);
    Q_INVOKABLE void setMemberAdmin(int userId, bool admin);
    Q_INVOKABLE QVariantList contacts() const;
    Q_INVOKABLE QVariantList addableContacts() const;
    Q_INVOKABLE QVariantMap userInfo(int userId) const { return _chatModel->userInfo(userId); }
    Q_INVOKABLE void requestUserInfo(int userId) { _chatModel->requestUserInfo(userId); }

    QVariantList members() const { return _chatModel->members(); }
    bool canManageMembers() const { return _chatModel->canManageMembers(); }
    bool isGroupOwner() const { return _chatModel->isGroupOwner(); }
    QString typingText() const { return _chatModel->currentTyping(); }
    QString description() const { return _chatModel->description(); }

signals:
    void currentChatChanged();
    void currentChatClosed();
    void membersChanged();
    void typingChanged();
    void userInfoChanged();

private:
    ChatModel *_chatModel;
    MessageModel *_messageModel;
    ChatService *_chatService;
    MessageService *_messageService;
};
