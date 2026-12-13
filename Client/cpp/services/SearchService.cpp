#include "SearchService.hpp"

SearchService::SearchService(Client *client,
                             SearchModel *searchModel,
                             AvatarStorage *avatarStorage,
                             QObject *parent)
    : QObject(parent)
    , _client(client)
    , _searchModel(searchModel)
    , _avatarStorage(avatarStorage)
{
    connect(_searchModel, &SearchModel::requestChatAvatar, this, &SearchService::requestChatAvatar);
}

void SearchService::search(const QString &query)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::Search << query;

    _client->sendMessage(MessageType::Search, payload);
}

void SearchService::requestChatAvatar(int chatId)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::GetChatAvatar << chatId;
    _client->sendMessage(MessageType::Search, payload);
}
