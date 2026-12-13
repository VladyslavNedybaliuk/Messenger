#pragma once

#include "../database/ChatTable.hpp"
#include "../database/MessageTable.hpp"
#include "../database/UserTable.hpp"
#include "AvatarStorage.hpp"
#include "Chat.hpp"
#include "UserModel.hpp"

#include <QAbstractListModel>
#include <QList>
#include <QTimer>
#include <QVariantList>
#include <QVariantMap>
#include <optional>

struct CurrentChat
{
    Q_GADGET
    Q_PROPERTY(int id MEMBER id)
    Q_PROPERTY(QString name MEMBER name)
    Q_PROPERTY(QUrl avatarUrl MEMBER avatarUrl)
    Q_PROPERTY(Chat::Type type MEMBER type)
    Q_PROPERTY(CurrentUser user MEMBER user)
    Q_PROPERTY(bool isGroup MEMBER isGroup)
    Q_PROPERTY(int ownerId MEMBER ownerId)

public:
    int id = -1;
    QString name;
    QUrl avatarUrl;
    Chat::Type type = Chat::Type::Direct;
    CurrentUser user;
    bool isGroup = false;
    int ownerId = -1;
};

class ChatModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        LastMessageRole,
        AvatarUrlRole,
        OnlineRole,
        PeerIdRole,
        IsGroupRole,
        PinnedRole,
        IsOwnerRole,
        UnreadRole,
        TypingRole,
        LastTimeRole,
        LastOwnRole,
        LastReadRole
    };

    explicit ChatModel(ChatTable *chatTable,
                       UserTable *userTable,
                       UserModel *userModel,
                       MessageTable *messageTable,
                       AvatarStorage *avatarStorage,
                       QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setChats(const QList<Chat> &chats);
    void onChatCreated(const Chat &chat);
    void openChatById(int chatId);
    void openChatByUser(User user);
    bool openChatWithUser(int userId);
    void updateLastMessageId(int chatId, int messageId);
    void incrementUnread(int chatId);
    void clearUnread(int chatId);
    void setReadUpTo(int chatId, int messageId);
    int readUpTo(int chatId) const { return _readUpTo.value(chatId, 0); }

    void removeChat(int chatId);
    void setSelfId(int userId);
    void setPinned(int chatId, bool pinned);
    void onGroupRenamed(int chatId, const QString &name);
    void onChatAvatarUpdated(int chatId, qint64 version);
    void onMembersLoaded(int chatId, int ownerId, const QList<User> &users, const QList<int> &adminIds, const QString &description, int selfId);
    void onMemberChanged(int chatId);
    void ensureUsers(const QList<int> &userIds);
    QVariantList members() const { return _members; }
    bool isGroupOwner() const { return _currentChat.isGroup && _currentChat.ownerId == _selfId; }
    bool canManageMembers() const { return isGroupOwner() || (_currentChat.isGroup && _adminIds.contains(_selfId)); }
    QString description() const { return _description; }
    QString senderName(int userId) const;
    static constexpr qint64 kTypingTtlMs = 5000;
    void onUserTyping(int chatId, int userId);
    void clearTyping(int chatId, int userId);
    void expireTyping(qint64 nowMs);
    QString typingText(int chatId) const;
    QString currentTyping() const { return typingText(_currentChat.id); }
    QUrl avatarUrlFor(int chatId) const;
    QVariantMap userInfo(int userId) const;
    void requestUserInfo(int userId);

    void setChatAvatarReady(int chatId, qint64 version);
    void setUserAvatarReady(int userId, qint64 version);

    QList<Chat> chats() const { return _chats; };
    CurrentChat currentChat() const { return _currentChat; }

    std::optional<Chat> findDirectWith(int peerId) const;
    std::optional<Chat> findById(int chatId) const;

    void clear();

signals:
    void currentChatChanged();
    void currentChatClosed();
    void membersChanged();
    void typingChanged();
    void senderNamesChanged();
    void userInfoChanged();
    void requestMembers(int chatId);
    void requestUsers(QList<int>);
    void requestPresence(QList<int>);
    void requestMessages(QList<int>);
    void requestUserAvatar(int);
    void requestChatAvatar(int);
    void chatsReloaded();
    void readChanged(int chatId);

private slots:
    void onUsersUpdated(const QSet<int> &userIds);
    void onPresenceUpdated(const QSet<int> &userIds);

private:
    void refreshCurrentChat();
    void notifyTyping(int chatId);

private:
    ChatTable *_chatTable;
    UserTable *_userTable;
    UserModel *_userModel;
    MessageTable *_messageTable;
    AvatarStorage *_avatarStorage;

    QList<Chat> _chats;
    CurrentChat _currentChat;
    QVariantList _members;
    QList<int> _adminIds;
    QString _description;
    QHash<int, int> _readUpTo;
    QHash<int, QHash<int, qint64>> _typing;
    QTimer _typingTimer;
    int _selfId = -1;
};
