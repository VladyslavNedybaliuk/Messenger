#pragma once

#include "../models/Chat.hpp"
#include "../services/UserService.hpp"
#include "AvatarStorage.hpp"

#include <qstring.h>

class ChatTable;
class ChatMemberTable;

struct ChatOpResult
{
    bool ok = false;
    QString error;
    static ChatOpResult success() { return {true, {}}; }
    static ChatOpResult failure(const QString &message) { return {false, message}; }
};

class ChatService
{
public:
    static constexpr int kMaxGroupMembers = 200;
    static constexpr int kMaxAvatarBytes = 512 * 1024;
    static constexpr int kMaxDescriptionLength = 256;

    ChatService(ChatTable *chatTable,
                ChatMemberTable *chatMemberTable,
                UserService *userService,
                AvatarStorage *avatarStorage);

    Chat findOrCreateDirectChat(int userA, int userB);

    int otherMemberId(int chatId, int userId);
    Chat createGroupChat(const QString &name, int ownerId, const QList<int> &memberIds);
    bool addMember(int chatId, int userId);
    bool isMember(int chatId, int userId);

    Chat getChat(int chatId);
    QList<int> memberIds(int chatId);
    QList<User> members(int chatId, int requesterId);
    ChatOpResult addMemberAsManager(int chatId, int actorId, int newUserId);
    ChatOpResult removeMemberAsManager(int chatId, int actorId, int targetId);
    ChatOpResult leave(int chatId, int userId);
    ChatOpResult renameGroupAsOwner(int chatId, int actorId, const QString &name);
    ChatOpResult setDescriptionAsManager(int chatId, int actorId, const QString &text);
    ChatOpResult setMemberRoleAsOwner(int chatId, int actorId, int targetId, bool admin);
    QString description(int chatId);
    QList<int> adminIds(int chatId);
    ChatOpResult setGroupAvatarAsManager(int chatId, int actorId, const QByteArray &bytes, qint64 &version);
    bool renameChat(int chatId, int userId, const QString &name);
    QList<int> peerIdsOf(int userId);

    QByteArray getChatAvatar(int chatId, int requesterId);
    qint64 getAvatarVersion(int chatId);

    QList<Chat> getUserChats(int userId);
    QList<Chat> search(const QString &query, int currentUserId, int limit = 20);

private:
    ChatTable *_chatTable;
    ChatMemberTable *_chatMemberTable;
    UserService *_userService;
    AvatarStorage *_avatarStorage;
};
