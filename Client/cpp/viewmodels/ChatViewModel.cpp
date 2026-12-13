#include "ChatViewModel.hpp"

#include <QDebug>

ChatViewModel::ChatViewModel(ChatModel *chatModel,
                             MessageModel *messageModel,
                             ChatService *chatService,
                             MessageService *messageService,
                             QObject *parent)
    : QObject(parent)
    , _chatModel(chatModel)
    , _messageModel(messageModel)
    , _chatService(chatService)
    , _messageService(messageService)
{
    connect(_chatModel, &ChatModel::currentChatChanged, this, &ChatViewModel::currentChatChanged);
    connect(_chatModel, &ChatModel::currentChatClosed, this, &ChatViewModel::currentChatClosed);
    connect(_chatModel, &ChatModel::membersChanged, this, &ChatViewModel::membersChanged);
    connect(_chatModel, &ChatModel::typingChanged, this, &ChatViewModel::typingChanged);
    connect(_chatModel, &ChatModel::currentChatChanged, this, &ChatViewModel::typingChanged);
    connect(_chatModel, &ChatModel::userInfoChanged, this, &ChatViewModel::userInfoChanged);
}

void ChatViewModel::openChatById(int chatId)
{
    _chatModel->openChatById(chatId);

    _messageService->getChatMessages(chatId);
}

void ChatViewModel::openDirectChat(int userId)
{
    if (const auto chat = _chatModel->findDirectWith(userId)) {
        openChatById(chat->id);
        return;
    }

    _messageModel->clear();
    _chatModel->openChatWithUser(userId);
}

void ChatViewModel::createGroup(const QString &name, const QList<int> &memberIds)
{
    const QString trimmed = name.trimmed();
    if (trimmed.isEmpty() || memberIds.isEmpty())
        return;

    _chatService->createGroup(trimmed, memberIds);
}

void ChatViewModel::addMember(int userId)
{
    const CurrentChat chat = _chatModel->currentChat();
    if (chat.isGroup && userId >= 0)
        _chatService->addMember(chat.id, userId);
}

void ChatViewModel::removeMember(int userId)
{
    const CurrentChat chat = _chatModel->currentChat();
    if (chat.isGroup && userId >= 0)
        _chatService->removeMember(chat.id, userId);
}

void ChatViewModel::pinChat(int chatId, bool pinned)
{
    _chatModel->setPinned(chatId, pinned);
}

void ChatViewModel::renameGroup(int chatId, const QString &name)
{
    const QString trimmed = name.trimmed();
    const auto chat = _chatModel->findById(chatId);
    if (chat && chat->type == Chat::Type::Group && !trimmed.isEmpty() && trimmed != chat->name)
        _chatService->renameGroup(chatId, trimmed);
}

void ChatViewModel::setGroupAvatar(const QUrl &fileUrl)
{
    const CurrentChat chat = _chatModel->currentChat();
    if (chat.isGroup && _chatModel->canManageMembers())
        _chatService->setGroupAvatar(chat.id, fileUrl);
}

void ChatViewModel::setGroupDescription(const QString &text)
{
    const CurrentChat chat = _chatModel->currentChat();
    const QString trimmed = text.trimmed();
    if (chat.isGroup && _chatModel->canManageMembers() && trimmed != _chatModel->description())
        _chatService->setGroupDescription(chat.id, trimmed);
}

void ChatViewModel::setMemberAdmin(int userId, bool admin)
{
    const CurrentChat chat = _chatModel->currentChat();
    if (chat.isGroup && _chatModel->isGroupOwner() && userId >= 0)
        _chatService->setMemberRole(chat.id, userId, admin);
}

void ChatViewModel::leaveGroup(int chatId)
{
    const auto chat = _chatModel->findById(chatId);
    if (chat && chat->type == Chat::Type::Group)
        _chatService->leaveChat(chatId);
}

QVariantList ChatViewModel::contacts() const
{
    QVariantList result;
    for (const Chat &c : _chatModel->chats()) {
        if (c.type != Chat::Type::Direct || c.peerId < 0)
            continue;
        QVariantMap m;
        m["userId"] = c.peerId;
        m["name"] = c.name;
        result.append(m);
    }
    return result;
}

QVariantList ChatViewModel::addableContacts() const
{
    QSet<int> present;
    for (const QVariant &v : _chatModel->members())
        present.insert(v.toMap().value("id").toInt());

    QVariantList result;
    for (const QVariant &v : contacts())
        if (!present.contains(v.toMap().value("userId").toInt()))
            result.append(v);
    return result;
}
