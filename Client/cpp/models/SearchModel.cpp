#include "SearchModel.hpp"

#include <QMetaObject>
#include <QUrl>

SearchModel::SearchModel(UserTable *userTable,
                         UserModel *userModel,
                         AvatarStorage *avatarStorage,
                         QObject *parent)
    : QAbstractListModel(parent)
    , _userTable(userTable)
    , _userModel(userModel)
    , _avatarStorage(avatarStorage)
{}

int SearchModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : _items.size();
}

QVariant SearchModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= _items.size())
        return {};

    const SearchItem &it = _items.at(index.row());
    return it.kind == SearchItem::UserKind ? userData(it.user, role) : chatData(it.chat, role);
}

QVariant SearchModel::userData(const User &u, int role) const
{
    switch (role) {
    case IsChatRole:
        return false;
    case IdRole:
        return u.id;
    case NameRole:
        return u.name;
    case SubtitleRole:
        return _userModel->statusText(u.id);
    case LoginRole:
        return u.login;
    case AvatarUrlRole:
        return _avatarStorage->avatarUrlForUser(u.id, u.avatarVersion);
    }
    return {};
}

QVariant SearchModel::chatData(const Chat &c, int role) const
{
    switch (role) {
    case IsChatRole:
        return true;
    case IdRole:
        return c.id;
    case NameRole:
        return c.name;
    case SubtitleRole:
        return "chatDataSubtitleRole";
    case AvatarUrlRole:
        return _avatarStorage->avatarUrlForChat(c.id, c.avatarVersion);
    }
    return {};
}

QHash<int, QByteArray> SearchModel::roleNames() const
{
    return {{IsChatRole, "isChat"},
            {IdRole, "id"},
            {NameRole, "name"},
            {SubtitleRole, "subtitle"},
            {LoginRole, "login"},
            {AvatarUrlRole, "avatarUrl"}};
}

void SearchModel::setResults(const QList<SearchItem> &items)
{
    for (const SearchItem &it : items) {
        if (it.kind == SearchItem::ChatKind) {
            if (it.chat.avatarVersion == 0)
                continue;
            if (_avatarStorage->exists(_avatarStorage->chatPath(it.chat.id, it.chat.avatarVersion)))
                continue;
            requestChatAvatar(it.chat.id);
        } else if (it.kind == SearchItem::UserKind) {
            _userTable->upsert(it.user);
            if (it.user.lastSeen > 0)
                _userTable->saveLastSeen(it.user.id, it.user.lastSeen);
            if (it.user.avatarVersion == 0)
                continue;
            if (_avatarStorage->exists(_avatarStorage->userPath(it.user.id, it.user.avatarVersion)))
                continue;
            requestUserAvatar(it.user.id);
        }
    }

    beginResetModel();
    _items = items;
    endResetModel();
}

void SearchModel::clear()
{
    if (_items.isEmpty())
        return;
    beginResetModel();
    _items.clear();
    endResetModel();
}

std::optional<User> SearchModel::userById(int userId) const
{
    for (const SearchItem &it : _items)
        if (it.kind == SearchItem::UserKind && it.user.id == userId)
            return it.user;
    return std::nullopt;
}

std::optional<Chat> SearchModel::chatById(int chatId) const
{
    for (const SearchItem &it : _items)
        if (it.kind == SearchItem::ChatKind && it.chat.id == chatId)
            return it.chat;
    return std::nullopt;
}

void SearchModel::setUserAvatarReady(int userId, qint64 version)
{
    for (int row = 0; row < _items.size(); ++row) {
        SearchItem &it = _items[row];
        if (it.kind == SearchItem::UserKind && it.user.id == userId) {
            it.user.avatarVersion = version;
            emit dataChanged(index(row), index(row), {AvatarUrlRole});
            return;
        }
    }
}

void SearchModel::setChatAvatarReady(int chatId)
{
    for (int row = 0; row < _items.size(); ++row) {
        const SearchItem &it = _items.at(row);
        if (it.kind == SearchItem::ChatKind && it.chat.id == chatId) {
            emit dataChanged(index(row), index(row), {AvatarUrlRole});
            return;
        }
    }
}
