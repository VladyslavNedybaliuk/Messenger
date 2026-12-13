#include "UserService.hpp"

UserService::UserService(Client *client,
                         UserModel *userModel,
                         ChatModel *chatModel,
                         SearchModel *searchModel,
                         QObject *parent)
    : QObject(parent)
    , _client(client)
    , _userModel(userModel)
    , _chatModel(chatModel)
    , _searchModel(searchModel)
{
    connect(_chatModel, &ChatModel::requestUsers, this, &UserService::requestUsers);
    connect(_chatModel, &ChatModel::requestPresence, this, &UserService::requestPresence);
    connect(_userModel, &UserModel::requestUserAvatar, this, &UserService::requestUserAvatar);
    connect(_userModel, &UserModel::requestProfile, this, &UserService::requestProfile);
    connect(_searchModel, &SearchModel::requestUserAvatar, this, &UserService::requestUserAvatar);
}

void UserService::requestUsers(const QList<int> &ids)
{
    if (ids.isEmpty())
        return;

    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::GetUsers << ids;

    _client->sendMessage(MessageType::User, payload);
}

void UserService::requestPresence(const QList<int> &ids)
{
    if (ids.isEmpty())
        return;

    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::GetPresence << ids;

    _client->sendMessage(MessageType::User, payload);
}

void UserService::requestUserAvatar(int userId)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::GetUserAvatar << userId;

    _client->sendMessage(MessageType::User, payload);
}

void UserService::requestProfile(int userId)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::GetProfile << userId;

    _client->sendMessage(MessageType::User, payload);
}
