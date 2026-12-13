#include "ChatService.hpp"
#include "AvatarEncoder.hpp"

ChatService::ChatService(Client *client,
                         ChatModel *chatModel,
                         SessionModel *sessionModel,
                         AvatarStorage *avatarStorage,
                         QObject *parent)
    : QObject(parent)
    , _client(client)
    , _chatModel(chatModel)
    , _sessionModel(sessionModel)
    , _avatarStorage(avatarStorage)
{
    connect(_sessionModel, &SessionModel::loginSuccess, this, &ChatService::getChats);
    connect(_chatModel, &ChatModel::requestChatAvatar, this, &ChatService::requestChatAvatar);
    connect(_chatModel, &ChatModel::requestUserAvatar, this, &ChatService::requestUserAvatar);
    connect(_chatModel, &ChatModel::requestMembers, this, &ChatService::requestMembers);
}

void ChatService::getChats()
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::GetChats;

    _client->sendMessage(MessageType::Chat, payload);
}

void ChatService::requestUserAvatar(int userId)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::GetUserAvatar << userId;
    _client->sendMessage(MessageType::User, payload);
}

void ChatService::requestChatAvatar(int chatId)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::GetChatAvatar << chatId;
    _client->sendMessage(MessageType::Chat, payload);
}

void ChatService::createGroup(const QString &name, const QList<int> &memberIds)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::CreateGroup << name << memberIds;
    _client->sendMessage(MessageType::Chat, payload);
}

void ChatService::requestMembers(int chatId)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::GetChatMembers << chatId;
    _client->sendMessage(MessageType::Chat, payload);
}

void ChatService::addMember(int chatId, int userId)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::AddMember << chatId << userId;
    _client->sendMessage(MessageType::Chat, payload);
}

void ChatService::removeMember(int chatId, int userId)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::RemoveMember << chatId << userId;
    _client->sendMessage(MessageType::Chat, payload);
}

void ChatService::leaveChat(int chatId)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::LeaveChat << chatId;
    _client->sendMessage(MessageType::Chat, payload);
}

void ChatService::setGroupAvatar(int chatId, const QUrl &fileUrl)
{
    QString error;
    const QByteArray bytes = AvatarEncoder::encode(fileUrl, &error);
    if (bytes.isEmpty()) {
        qWarning() << error;
        emit errorOccurred(error);
        return;
    }

    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::SetChatAvatar << chatId << bytes;
    _client->sendMessage(MessageType::Chat, payload);
}

void ChatService::setGroupDescription(int chatId, const QString &text)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::SetChatDescription << chatId << text;
    _client->sendMessage(MessageType::Chat, payload);
}

void ChatService::setMemberRole(int chatId, int userId, bool admin)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::SetMemberRole << chatId << userId << static_cast<int>(admin ? 1 : 0);
    _client->sendMessage(MessageType::Chat, payload);
}

void ChatService::renameGroup(int chatId, const QString &name)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::RenameGroup << chatId << name;
    _client->sendMessage(MessageType::Chat, payload);
}
