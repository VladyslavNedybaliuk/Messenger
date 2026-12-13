#include "ChatHandler.hpp"
#include "ResponseBuilder.hpp"

#include <QDebug>

ChatHandler::ChatHandler(ChatService *chatService,
                         UserService *userService,
                         MessageService *messageService)
    : _chatService(chatService)
    , _userService(userService)
    , _messageService(messageService)
{}

void ChatHandler::announce(HandlerResult &result,
                           int chatId,
                           int actorId,
                           const QString &text,
                           const QList<int> &recipients)
{
    const Message message = _messageService->sendSystemMessage(chatId, actorId, text);
    if (message.serverId == -1)
        return;
    const Response push = ResponseBuilder::makeResponse(MessageType::Message, Action::NewMessage, message);
    for (int memberId : recipients)
        result.pushes.push_back({memberId, push});
}

HandlerResult ChatHandler::handle(const QByteArray &payload, int userId)
{
    QDataStream in(payload);

    quint8 rawAction;
    in >> rawAction;

    Action action = static_cast<Action>(rawAction);

    switch (action) {
    case Action::GetChats: {
        qDebug() << "GetChats" << userId;

        QList<Chat> chats = _chatService->getUserChats(userId);

        HandlerResult result = ResponseBuilder::success(MessageType::Chat,
                                                        Action::ChatsLoaded,
                                                        chats);
        return result;
    }

    case Action::GetChatAvatar: {
        int chatId;
        in >> chatId;
        qDebug() << "GetChatAvatar" << chatId;

        QByteArray bytes = _chatService->getChatAvatar(chatId, userId);

        if (bytes.isEmpty())
            return ResponseBuilder::error(MessageType::Chat, "GetChatAvatar: empty");

        HandlerResult result = ResponseBuilder::success(MessageType::Chat,
                                                        Action::ChatAvatarData,
                                                        chatId,
                                                        _chatService->getAvatarVersion(chatId),
                                                        bytes);
        return result;
    }

    case Action::SetChatAvatar: {
        int chatId;
        QByteArray bytes;
        in >> chatId >> bytes;
        qDebug() << "SetChatAvatar" << chatId << bytes.size();

        qint64 version = 0;
        const ChatOpResult op = _chatService->setGroupAvatarAsManager(chatId, userId, bytes, version);
        if (!op.ok)
            return ResponseBuilder::error(MessageType::Chat, op.error);

        HandlerResult result;
        const Response updated = ResponseBuilder::makeResponse(MessageType::Chat,
                                                               Action::ChatAvatarUpdated,
                                                               chatId,
                                                               version);
        result.responses.push_back(updated);
        for (int memberId : _chatService->memberIds(chatId))
            if (memberId != userId)
                result.pushes.push_back({memberId, updated});
        return result;
    }

    case Action::CreateGroup: {
        QString name;
        QList<int> memberIds;
        in >> name >> memberIds;

        name = name.trimmed();
        if (name.isEmpty() || name.size() > 64)
            return ResponseBuilder::error(MessageType::Chat, "Invalid group name");

        QSet<int> unique(memberIds.begin(), memberIds.end());
        unique.remove(userId);
        if (unique.isEmpty() || unique.size() > 200)
            return ResponseBuilder::error(MessageType::Chat, "Invalid members count");

        const Chat chat = _chatService->createGroupChat(name, userId, unique.values());
        if (chat.id < 0)
            return ResponseBuilder::error(MessageType::Chat, "Failed to create group");

        HandlerResult result;
        result.responses.push_back(
            ResponseBuilder::makeResponse(MessageType::Chat, Action::ChatCreated, chat));

        for (int memberId : std::as_const(unique))
            result.pushes.push_back(
                {memberId,
                 ResponseBuilder::makeResponse(MessageType::Chat, Action::ChatCreated, chat)});

        return result;
    }

    case Action::AddMember: {
        int chatId, newMemberId;
        in >> chatId >> newMemberId;

        if (chatId == -1 || newMemberId == -1)
            return ResponseBuilder::error(MessageType::Chat, "chat_id and user_id are required");

        const ChatOpResult op = _chatService->addMemberAsManager(chatId, userId, newMemberId);
        if (!op.ok)
            return ResponseBuilder::error(MessageType::Chat, op.error);

        HandlerResult result;
        result.responses.push_back(ResponseBuilder::makeResponse(MessageType::Chat,
                                                                 Action::MemberAdded,
                                                                 chatId,
                                                                 newMemberId));

        const Chat chat = _chatService->getChat(chatId);
        result.pushes.push_back(
            {newMemberId,
             ResponseBuilder::makeResponse(MessageType::Chat, Action::ChatCreated, chat)});
        for (int memberId : _chatService->memberIds(chatId)) {
            if (memberId == userId || memberId == newMemberId)
                continue;
            result.pushes.push_back({memberId,
                                     ResponseBuilder::makeResponse(MessageType::Chat,
                                                                   Action::MemberAdded,
                                                                   chatId,
                                                                   newMemberId)});
        }
        announce(result,
                 chatId,
                 userId,
                 _userService->getById(userId).name + QStringLiteral(" added ")
                     + _userService->getById(newMemberId).name,
                 _chatService->memberIds(chatId));
        return result;
    }

    case Action::RemoveMember: {
        int chatId, targetId;
        in >> chatId >> targetId;

        const ChatOpResult op = _chatService->removeMemberAsManager(chatId, userId, targetId);
        if (!op.ok)
            return ResponseBuilder::error(MessageType::Chat, op.error);

        HandlerResult result;
        const Response removed = ResponseBuilder::makeResponse(MessageType::Chat,
                                                               Action::MemberRemoved,
                                                               chatId,
                                                               targetId);
        result.responses.push_back(removed);
        result.pushes.push_back({targetId, removed});
        for (int memberId : _chatService->memberIds(chatId))
            if (memberId != userId)
                result.pushes.push_back({memberId, removed});
        announce(result,
                 chatId,
                 userId,
                 _userService->getById(userId).name + QStringLiteral(" removed ")
                     + _userService->getById(targetId).name,
                 _chatService->memberIds(chatId));
        return result;
    }

    case Action::RenameGroup: {
        int chatId;
        QString name;
        in >> chatId >> name;

        name = name.trimmed();
        if (name.isEmpty() || name.size() > 64)
            return ResponseBuilder::error(MessageType::Chat, "Invalid group name");

        const ChatOpResult op = _chatService->renameGroupAsOwner(chatId, userId, name);
        if (!op.ok)
            return ResponseBuilder::error(MessageType::Chat, op.error);

        HandlerResult result;
        const Response renamed = ResponseBuilder::makeResponse(MessageType::Chat,
                                                               Action::GroupRenamed,
                                                               chatId,
                                                               name);
        result.responses.push_back(renamed);
        for (int memberId : _chatService->memberIds(chatId))
            if (memberId != userId)
                result.pushes.push_back({memberId, renamed});
        return result;
    }

    case Action::SetChatDescription: {
        int chatId;
        QString text;
        in >> chatId >> text;

        text = text.trimmed();
        const ChatOpResult op = _chatService->setDescriptionAsManager(chatId, userId, text);
        if (!op.ok)
            return ResponseBuilder::error(MessageType::Chat, op.error);

        HandlerResult result;
        const Response updated = ResponseBuilder::makeResponse(MessageType::Chat,
                                                               Action::ChatDescriptionUpdated,
                                                               chatId,
                                                               text);
        result.responses.push_back(updated);
        for (int memberId : _chatService->memberIds(chatId))
            if (memberId != userId)
                result.pushes.push_back({memberId, updated});
        return result;
    }

    case Action::SetMemberRole: {
        int chatId, targetId, role;
        in >> chatId >> targetId >> role;

        if (role != 0 && role != 1)
            return ResponseBuilder::error(MessageType::Chat, "Invalid role");

        const ChatOpResult op = _chatService->setMemberRoleAsOwner(chatId, userId, targetId, role == 1);
        if (!op.ok)
            return ResponseBuilder::error(MessageType::Chat, op.error);

        HandlerResult result;
        const Response changed = ResponseBuilder::makeResponse(MessageType::Chat,
                                                               Action::MemberRoleChanged,
                                                               chatId,
                                                               targetId,
                                                               role);
        result.responses.push_back(changed);
        for (int memberId : _chatService->memberIds(chatId))
            if (memberId != userId)
                result.pushes.push_back({memberId, changed});
        return result;
    }

    case Action::LeaveChat: {
        int chatId;
        in >> chatId;

        const ChatOpResult op = _chatService->leave(chatId, userId);
        if (!op.ok)
            return ResponseBuilder::error(MessageType::Chat, op.error);

        HandlerResult result;
        const Response left = ResponseBuilder::makeResponse(MessageType::Chat,
                                                            Action::MemberRemoved,
                                                            chatId,
                                                            userId);
        result.responses.push_back(left);
        const QList<int> remaining = _chatService->memberIds(chatId);
        for (int memberId : remaining)
            result.pushes.push_back({memberId, left});
        if (!remaining.isEmpty())
            announce(result,
                     chatId,
                     userId,
                     _userService->getById(userId).name + QStringLiteral(" left the group"),
                     remaining);
        return result;
    }

    case Action::GetChatMembers: {
        int chatId;
        in >> chatId;

        if (!_chatService->isMember(chatId, userId))
            return ResponseBuilder::error(MessageType::Chat, "Not a member of this chat");

        const Chat chat = _chatService->getChat(chatId);
        const QList<User> members = _chatService->members(chatId, userId);
        return ResponseBuilder::success(MessageType::Chat,
                                        Action::ChatMembersLoaded,
                                        chatId,
                                        chat.ownerId,
                                        members,
                                        _chatService->adminIds(chatId),
                                        _chatService->description(chatId));
    }
    default:
        return ResponseBuilder::error(MessageType::Message, "Unknown action");
    }

    return ResponseBuilder::error(MessageType::Chat, "Unknown type Chat Handler");
}
