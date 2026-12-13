#include "ChatService.hpp"
#include "../database/ChatMemberTable.hpp"
#include "../database/ChatTable.hpp"

#include <QDebug>

ChatService::ChatService(ChatTable *chatTable,
                         ChatMemberTable *chatMemberTable,
                         UserService *userService,
                         AvatarStorage *avatarStorage)
    : _chatTable(chatTable)
    , _chatMemberTable(chatMemberTable)
    , _userService(userService)
    , _avatarStorage(avatarStorage)
{}

Chat ChatService::findOrCreateDirectChat(int userA, int userB)
{
    Chat chat = _chatTable->findDirectChat(userA, userB);
    if (chat.id != -1) {
        return chat;
    }

    chat = _chatTable->createDirect();
    if (chat.id == -1) {
        qDebug() << "findOrCreateDirectChat error: failed to create chat";
        return chat;
    }

    if (!_chatMemberTable->add(chat.id, userA) || !_chatMemberTable->add(chat.id, userB)) {
        qDebug() << "findOrCreateDirectChat error: failed to add members";
        _chatTable->remove(chat.id);
        chat.id = -1;
        return chat;
    }

    return chat;
}

int ChatService::otherMemberId(int chatId, int userId)
{
    return _chatTable->otherMemberId(chatId, userId);
}

Chat ChatService::createGroupChat(const QString &name, int ownerId, const QList<int> &memberIds)
{
    QList<int> all = memberIds;
    all.prepend(ownerId);

    if (_userService->getByIds(all).size() != all.size()) {
        qDebug() << "createGroupChat error: unknown member";
        return {};
    }

    const int chatId = _chatTable->createGroup(name, ownerId);
    if (chatId < 0)
        return {};

    if (!_chatMemberTable->addMembers(chatId, all, ownerId)) {
        _chatTable->remove(chatId);
        return {};
    }

    Chat chat;
    chat.id = chatId;
    chat.type = Chat::Type::Group;
    chat.name = name;
    chat.ownerId = ownerId;
    chat.peerId = -1;
    return chat;
}

bool ChatService::addMember(int chatId, int userId)
{
    return _chatMemberTable->add(chatId, userId);
}

bool ChatService::isMember(int chatId, int userId)
{
    return _chatMemberTable->isMember(chatId, userId);
}

QList<Chat> ChatService::search(const QString &query, int currentUserId, int limit)
{
    return _chatTable->search(query, currentUserId, limit);
}

QList<Chat> ChatService::getUserChats(int userId)
{
    return _chatTable->findByUserId(userId);
}

QByteArray ChatService::getChatAvatar(int chatId, int requesterId)
{
    if (!isMember(chatId, requesterId))
        return {};

    if (_chatTable->findById(chatId).type != Chat::Type::Direct)
        return _avatarStorage->read(_avatarStorage->chatPath(chatId));

    const int peerId = _chatTable->otherMemberId(chatId, requesterId);
    if (peerId < 0)
        return {};

    return _userService->getAvatar(peerId);
}

qint64 ChatService::getAvatarVersion(int chatId)
{
    return _chatTable->getAvatarVersion(chatId);
}

static bool isManager(const Chat &chat, ChatMemberTable *members, int userId)
{
    return chat.ownerId == userId || members->role(chat.id, userId) == QStringLiteral("admin");
}

ChatOpResult ChatService::setGroupAvatarAsManager(int chatId,
                                                int actorId,
                                                const QByteArray &bytes,
                                                qint64 &version)
{
    const Chat chat = _chatTable->findById(chatId);
    if (chat.id == -1)
        return ChatOpResult::failure("Chat not found");
    if (chat.type != Chat::Type::Group)
        return ChatOpResult::failure("Only group chats can have a group photo");
    if (!isManager(chat, _chatMemberTable, actorId))
        return ChatOpResult::failure("Only the group owner or an admin can change the group photo");

    const bool jpeg = bytes.size() >= 4 && static_cast<uchar>(bytes[0]) == 0xFF
                      && static_cast<uchar>(bytes[1]) == 0xD8 && static_cast<uchar>(bytes[2]) == 0xFF;
    if (!jpeg || bytes.size() > kMaxAvatarBytes)
        return ChatOpResult::failure("Invalid group photo");

    if (!_avatarStorage->save(_avatarStorage->chatPath(chatId), bytes))
        return ChatOpResult::failure("Failed to save group photo");
    if (!_chatTable->bumpAvatarVersion(chatId))
        return ChatOpResult::failure("Failed to update group photo");

    version = _chatTable->getAvatarVersion(chatId);
    return ChatOpResult::success();
}

ChatOpResult ChatService::renameGroupAsOwner(int chatId, int actorId, const QString &name)
{
    const Chat chat = _chatTable->findById(chatId);
    if (chat.id == -1)
        return ChatOpResult::failure("Chat not found");
    if (chat.type != Chat::Type::Group)
        return ChatOpResult::failure("Only group chats can be renamed");
    if (chat.ownerId != actorId)
        return ChatOpResult::failure("Only the group owner can rename the group");
    if (!_chatTable->setName(chatId, name))
        return ChatOpResult::failure("Failed to rename group");
    return ChatOpResult::success();
}

ChatOpResult ChatService::setDescriptionAsManager(int chatId, int actorId, const QString &text)
{
    const Chat chat = _chatTable->findById(chatId);
    if (chat.id == -1)
        return ChatOpResult::failure("Chat not found");
    if (chat.type != Chat::Type::Group)
        return ChatOpResult::failure("Only group chats have a description");
    if (!isManager(chat, _chatMemberTable, actorId))
        return ChatOpResult::failure("Only the group owner or an admin can change the description");
    if (text.size() > kMaxDescriptionLength)
        return ChatOpResult::failure("Description is too long");
    if (!_chatTable->setDescription(chatId, text))
        return ChatOpResult::failure("Failed to change the description");
    return ChatOpResult::success();
}

ChatOpResult ChatService::setMemberRoleAsOwner(int chatId, int actorId, int targetId, bool admin)
{
    const Chat chat = _chatTable->findById(chatId);
    if (chat.id == -1)
        return ChatOpResult::failure("Chat not found");
    if (chat.type != Chat::Type::Group)
        return ChatOpResult::failure("Roles exist in group chats only");
    if (chat.ownerId != actorId)
        return ChatOpResult::failure("Only the group owner can change roles");
    if (targetId == chat.ownerId)
        return ChatOpResult::failure("The owner's role cannot be changed");
    if (!_chatMemberTable->isMember(chatId, targetId))
        return ChatOpResult::failure("User is not a member");
    if (!_chatMemberTable->setRole(chatId, targetId, admin ? QStringLiteral("admin") : QStringLiteral("member")))
        return ChatOpResult::failure("Failed to change the role");
    return ChatOpResult::success();
}

QString ChatService::description(int chatId)
{
    return _chatTable->description(chatId);
}

QList<int> ChatService::adminIds(int chatId)
{
    return _chatMemberTable->adminIds(chatId);
}

bool ChatService::renameChat(int chatId, int userId, const QString &name)
{
    return _chatMemberTable->setCustomName(chatId, userId, name.trimmed());
}

QList<int> ChatService::peerIdsOf(int userId)
{
    return _chatMemberTable->peerIdsOf(userId);
}

Chat ChatService::getChat(int chatId)
{
    return _chatTable->findById(chatId);
}

QList<int> ChatService::memberIds(int chatId)
{
    return _chatMemberTable->memberIds(chatId);
}

QList<User> ChatService::members(int chatId, int requesterId)
{
    if (!isMember(chatId, requesterId))
        return {};
    return _userService->getByIds(_chatMemberTable->memberIds(chatId));
}

ChatOpResult ChatService::addMemberAsManager(int chatId, int actorId, int newUserId)
{
    const Chat chat = _chatTable->findById(chatId);
    if (chat.id == -1)
        return ChatOpResult::failure("Chat not found");
    if (chat.type != Chat::Type::Group)
        return ChatOpResult::failure("Members can be added to group chats only");
    if (!isManager(chat, _chatMemberTable, actorId))
        return ChatOpResult::failure("Only the group owner or an admin can add members");
    if (_userService->getById(newUserId).id == -1)
        return ChatOpResult::failure("User not found");
    if (_chatMemberTable->isMember(chatId, newUserId))
        return ChatOpResult::failure("User is already a member");
    if (_chatMemberTable->memberCount(chatId) >= kMaxGroupMembers)
        return ChatOpResult::failure("Group is full");
    if (!_chatMemberTable->add(chatId, newUserId))
        return ChatOpResult::failure("Failed to add member");
    return ChatOpResult::success();
}

ChatOpResult ChatService::removeMemberAsManager(int chatId, int actorId, int targetId)
{
    const Chat chat = _chatTable->findById(chatId);
    if (chat.id == -1)
        return ChatOpResult::failure("Chat not found");
    if (chat.type != Chat::Type::Group)
        return ChatOpResult::failure("Members can be removed from group chats only");
    if (!isManager(chat, _chatMemberTable, actorId))
        return ChatOpResult::failure("Only the group owner or an admin can remove members");
    if (targetId == actorId)
        return ChatOpResult::failure("Use leave to exit the group");
    if (!_chatMemberTable->isMember(chatId, targetId))
        return ChatOpResult::failure("User is not a member");
    if (targetId == chat.ownerId)
        return ChatOpResult::failure("The group owner cannot be removed");
    if (chat.ownerId != actorId && _chatMemberTable->role(chatId, targetId) == QStringLiteral("admin"))
        return ChatOpResult::failure("Only the group owner can remove an admin");
    if (!_chatMemberTable->remove(chatId, targetId))
        return ChatOpResult::failure("User is not a member");
    return ChatOpResult::success();
}

ChatOpResult ChatService::leave(int chatId, int userId)
{
    const Chat chat = _chatTable->findById(chatId);
    if (chat.id == -1)
        return ChatOpResult::failure("Chat not found");
    if (chat.type != Chat::Type::Group)
        return ChatOpResult::failure("Only group chats can be left");
    if (!_chatMemberTable->remove(chatId, userId))
        return ChatOpResult::failure("Not a member of this chat");

    if (chat.ownerId == userId) {
        const int heir = _chatMemberTable->oldestMember(chatId, userId);
        if (heir < 0) {
            _chatTable->remove(chatId);
        } else {
            _chatTable->setOwner(chatId, heir);
            _chatMemberTable->setRole(chatId, heir, QStringLiteral("owner"));
        }
    }
    return ChatOpResult::success();
}
