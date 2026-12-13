#include "ChatModel.hpp"

#include <QDateTime>
#include <QDebug>

#include <algorithm>

ChatModel::ChatModel(ChatTable *chatTable,
                     UserTable *userTable,
                     UserModel *userModel,
                     MessageTable *messageTable,
                     AvatarStorage *avatarStorage,
                     QObject *parent)
    : QAbstractListModel(parent)
    , _chatTable(chatTable)
    , _userTable(userTable)
    , _userModel(userModel)
    , _messageTable(messageTable)
    , _avatarStorage(avatarStorage)
{
    _chats = _chatTable->findAll();

    _typingTimer.setInterval(1000);
    connect(&_typingTimer, &QTimer::timeout, this, [this] {
        expireTyping(QDateTime::currentMSecsSinceEpoch());
    });

    connect(userModel, &UserModel::usersUpdated, this, &ChatModel::onUsersUpdated);
    connect(userModel, &UserModel::presenceUpdated, this, &ChatModel::onPresenceUpdated);
    connect(userModel, &UserModel::profileUpdated, this, &ChatModel::refreshCurrentChat);
    connect(userModel, &UserModel::profileUpdated, this, &ChatModel::userInfoChanged);
    connect(userModel, &UserModel::usersUpdated, this, &ChatModel::userInfoChanged);
    connect(userModel, &UserModel::presenceUpdated, this, &ChatModel::userInfoChanged);
}

int ChatModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : _chats.size();
}

QVariant ChatModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= _chats.size())
        return {};

    const Chat &c = _chats.at(index.row());
    switch (role) {
    case IdRole:
        return c.id;
    case NameRole:
        return c.name;
    case LastMessageRole: {
        const Message last = _messageTable->findByServerId(c.id, c.lastMessageId);
        if (c.type != Chat::Type::Group || last.content.isEmpty()
            || last.type == Message::Type::System)
            return last.content;

        const QString who = last.senderId == _selfId ? tr("You")
                                                     : senderName(last.senderId).section(' ', 0, 0);
        return who.isEmpty() ? last.content : who + QStringLiteral(": ") + last.content;
    }
    case AvatarUrlRole:
        return avatarUrlFor(c.id);
    case OnlineRole:
        return c.type == Chat::Type::Direct && _userModel->isOnline(c.peerId);
    case PeerIdRole:
        return c.type == Chat::Type::Direct ? c.peerId : -1;
    case IsGroupRole:
        return c.type == Chat::Type::Group;
    case PinnedRole:
        return c.pinned;
    case IsOwnerRole:
        return c.type == Chat::Type::Group && _selfId >= 0 && c.ownerId == _selfId;
    case UnreadRole:
        return c.unreadCount;
    case TypingRole:
        return typingText(c.id);
    case LastTimeRole: {
        const Message last = _messageTable->findByServerId(c.id, c.lastMessageId);
        if (last.serverId == -1 || last.createdAt <= 0)
            return {};
        return last.createdAt * 1000;
    }
    case LastOwnRole: {
        const Message last = _messageTable->findByServerId(c.id, c.lastMessageId);
        return last.serverId != -1 && last.senderId == _selfId
               && last.type == Message::Type::Text;
    }
    case LastReadRole: {
        const Message last = _messageTable->findByServerId(c.id, c.lastMessageId);
        return last.serverId != -1 && last.senderId == _selfId && last.type == Message::Type::Text
               && last.serverId <= _readUpTo.value(c.id, 0);
    }
    }

    return {};
}

QHash<int, QByteArray> ChatModel::roleNames() const
{
    return {{IdRole, "chatId"},
            {NameRole, "name"},
            {LastMessageRole, "lastMessage"},
            {AvatarUrlRole, "avatarUrl"},
            {OnlineRole, "online"},
            {PeerIdRole, "peerId"},
            {IsGroupRole, "isGroup"},
            {PinnedRole, "pinned"},
            {IsOwnerRole, "isOwner"},
            {UnreadRole, "unread"},
            {TypingRole, "typing"},
            {LastTimeRole, "updatedAt"},
            {LastOwnRole, "lastOwn"},
            {LastReadRole, "lastRead"}};
}

void ChatModel::setChats(const QList<Chat> &chats)
{
    QSet<int> serverIds;
    for (const Chat &c : chats)
        serverIds.insert(c.id);
    for (const Chat &c : _chatTable->findAll())
        if (!serverIds.contains(c.id))
            removeChat(c.id);

    _chatTable->upsertMany(chats);
    for (const Chat &c : chats)
        setReadUpTo(c.id, c.readUpTo);

    beginResetModel();
    _chats = _chatTable->findAll();
    endResetModel();

    QList<int> missingUsers;
    QList<int> missingMessages;

    for (const Chat &c : chats) {
        if (c.type == Chat::Type::Direct && c.peerId >= 0 && !_userTable->findById(c.peerId))
            missingUsers.append(c.peerId);

        if (c.lastMessageId > 0
            && _messageTable->findByServerId(c.id, c.lastMessageId).serverId == -1)
            missingMessages.append(c.lastMessageId);
    }
    for (const Chat &c : chats) {
        if (c.type == Chat::Type::Group && c.avatarVersion > 0
            && !_avatarStorage->exists(_avatarStorage->chatPath(c.id, c.avatarVersion)))
            emit requestChatAvatar(c.id);
    }

    if (!missingUsers.isEmpty())
        emit requestUsers(missingUsers);
    if (!missingMessages.isEmpty())
        emit requestMessages(missingMessages);

    emit chatsReloaded();
}

void ChatModel::incrementUnread(int chatId)
{
    for (int row = 0; row < _chats.size(); ++row) {
        if (_chats[row].id != chatId)
            continue;
        _chats[row].unreadCount++;
        _chatTable->incrementUnread(chatId);
        emit dataChanged(index(row), index(row), {UnreadRole});
        return;
    }
}

void ChatModel::clearUnread(int chatId)
{
    for (int row = 0; row < _chats.size(); ++row) {
        if (_chats[row].id != chatId)
            continue;
        if (_chats[row].unreadCount == 0)
            return;
        _chats[row].unreadCount = 0;
        _chatTable->resetUnread(chatId);
        emit dataChanged(index(row), index(row), {UnreadRole});
        return;
    }
}

void ChatModel::setReadUpTo(int chatId, int messageId)
{
    if (messageId <= _readUpTo.value(chatId, 0))
        return;
    _readUpTo[chatId] = messageId;
    for (int row = 0; row < _chats.size(); ++row) {
        if (_chats[row].id == chatId) {
            emit dataChanged(index(row), index(row), {LastReadRole});
            break;
        }
    }
    emit readChanged(chatId);
}

void ChatModel::onUsersUpdated(const QSet<int> &userIds)
{
    emit senderNamesChanged();

    if (!_chats.isEmpty())
        emit dataChanged(index(0), index(_chats.size() - 1), {LastMessageRole, LastTimeRole, LastOwnRole});

    const QList<Chat> chats = _chatTable->findAll();
    for (int row = 0; row < _chats.size(); ++row) {
        if (!userIds.contains(_chats[row].peerId))
            continue;
        for (const Chat &c : chats) {
            if (c.id == _chats[row].id) {
                _chats[row].name = c.name;
                emit dataChanged(index(row), index(row), {NameRole, AvatarUrlRole});
                break;
            }
        }
    }
}

void ChatModel::onChatCreated(const Chat &chat)
{
    const bool isNew = !findById(chat.id);

    if (isNew) {
        _chatTable->upsert(chat);
        const auto fresh = _chatTable->findById(chat.id);

        beginInsertRows(QModelIndex(), 0, 0);
        _chats.prepend(fresh ? *fresh : chat);
        endInsertRows();

        if (chat.type == Chat::Type::Direct && chat.peerId >= 0
            && !_userTable->findById(chat.peerId))
            emit requestUsers({chat.peerId});
        if (chat.type == Chat::Type::Direct && chat.peerId >= 0)
            emit requestPresence({chat.peerId});
    }

    if (chat.type == Chat::Type::Direct && _currentChat.id == -1 && !_currentChat.isGroup
        && _currentChat.user.id >= 0 && _currentChat.user.id == chat.peerId) {
        _currentChat.id = chat.id;
        emit currentChatChanged();
    }
}

std::optional<Chat> ChatModel::findById(int chatId) const
{
    for (const Chat &c : _chats)
        if (c.id == chatId)
            return c;
    return std::nullopt;
}

std::optional<Chat> ChatModel::findDirectWith(int peerId) const
{
    for (const Chat &c : _chats)
        if (c.type == Chat::Type::Direct && c.peerId == peerId)
            return c;
    return std::nullopt;
}

QUrl ChatModel::avatarUrlFor(int chatId) const
{
    const auto chat = findById(chatId);
    if (!chat)
        return {};
    return chat->type == Chat::Type::Direct
               ? _avatarStorage->avatarUrlForUser(chat->peerId, _userTable->avatarVersion(chat->peerId))
               : _avatarStorage->avatarUrlForChat(chat->id, chat->avatarVersion);
}

void ChatModel::openChatById(int chatId)
{
    _currentChat = {};
    _members.clear();
    _adminIds.clear();
    _description.clear();
    emit membersChanged();

    if (auto chat = findById(chatId)) {
        _currentChat.id = chat->id;
        _currentChat.name = chat->name;
        _currentChat.isGroup = chat->type == Chat::Type::Group;
        _currentChat.ownerId = chat->ownerId;

        if (chat->type == Chat::Type::Direct) {
            _currentChat.user.id = chat->peerId;
            _currentChat.avatarUrl = _avatarStorage->avatarUrlForUser(chat->peerId,
                                                                      _userTable->avatarVersion(
                                                                          chat->peerId));
            _currentChat.user.lastSeen = _userModel->statusText(chat->peerId);
        }

        else {
            _currentChat.avatarUrl = _avatarStorage->avatarUrlForChat(chatId, chat->avatarVersion);
            emit requestMembers(chatId);
        }

        emit currentChatChanged();
    }
}

void ChatModel::openChatByUser(User user)
{
    _currentChat = {};

    _currentChat.name = user.name;
    _currentChat.user.id = user.id;
    _currentChat.avatarUrl = _avatarStorage->avatarUrlForUser(user.id, user.avatarVersion);
    _currentChat.user.lastSeen = _userModel->statusText(user.id);

    emit currentChatChanged();
    emit requestPresence({user.id});
}

bool ChatModel::openChatWithUser(int userId)
{
    const auto user = _userTable->findById(userId);
    if (!user)
        return false;
    openChatByUser(*user);
    return true;
}

void ChatModel::updateLastMessageId(int chatId, int messageId)
{
    for (int row = 0; row < _chats.size(); ++row) {
        if (_chats[row].id != chatId)
            continue;

        if (messageId < _chats[row].lastMessageId)
            return;

        _chats[row].lastMessageId = messageId;
        _chatTable->updateLastMessage(chatId, messageId);

        if (_chats[row].type == Chat::Type::Group) {
            const Message last = _messageTable->findByServerId(chatId, messageId);
            if (last.serverId != -1 && last.senderId != _selfId)
                ensureUsers({last.senderId});
        }

        emit dataChanged(index(row), index(row), {LastMessageRole, LastTimeRole, LastOwnRole, LastReadRole});
        return;
    }
}

void ChatModel::setUserAvatarReady(int userId, qint64 version)
{
    for (int i = 0; i < _chats.size(); ++i) {
        Chat &c = _chats[i];
        if (c.type == Chat::Type::Direct && c.peerId == userId) {
            emit dataChanged(index(i), index(i), {AvatarUrlRole});
        }
    }
}

void ChatModel::onChatAvatarUpdated(int chatId, qint64 version)
{
    const auto chat = findById(chatId);
    if (!chat || chat->type != Chat::Type::Group || version <= chat->avatarVersion)
        return;

    emit requestChatAvatar(chatId);
}

void ChatModel::setChatAvatarReady(int chatId, qint64 version)
{
    _chatTable->setAvatarVersion(chatId, version);
    for (int i = 0; i < _chats.size(); ++i) {
        if (_chats[i].id == chatId) {
            _chats[i].avatarVersion = version;
            emit dataChanged(index(i), index(i), {AvatarUrlRole});
            break;
        }
    }

    if (_currentChat.id == chatId) {
        _currentChat.avatarUrl = _avatarStorage->avatarUrlForChat(chatId, version);
        emit currentChatChanged();
    }
}

void ChatModel::clear()
{
    _typing.clear();
    _typingTimer.stop();
    if (_chats.isEmpty())
        return;
    _readUpTo.clear();
    beginResetModel();
    _chats.clear();
    endResetModel();
}

void ChatModel::onUserTyping(int chatId, int userId)
{
    if (userId == _selfId || !findById(chatId))
        return;

    const bool added = !_typing.value(chatId).contains(userId);
    _typing[chatId][userId] = QDateTime::currentMSecsSinceEpoch() + kTypingTtlMs;
    if (!_typingTimer.isActive())
        _typingTimer.start();
    if (senderName(userId).isEmpty())
        ensureUsers({userId});
    if (added)
        notifyTyping(chatId);
}

void ChatModel::clearTyping(int chatId, int userId)
{
    auto chat = _typing.find(chatId);
    if (chat == _typing.end() || !chat->remove(userId))
        return;
    if (chat->isEmpty())
        _typing.erase(chat);
    notifyTyping(chatId);
}

void ChatModel::expireTyping(qint64 nowMs)
{
    QList<int> changed;
    for (auto chat = _typing.begin(); chat != _typing.end();) {
        const int before = chat->size();
        for (auto user = chat->begin(); user != chat->end();)
            user = user.value() <= nowMs ? chat->erase(user) : std::next(user);
        if (chat->size() != before)
            changed.append(chat.key());
        chat = chat->isEmpty() ? _typing.erase(chat) : std::next(chat);
    }

    if (_typing.isEmpty())
        _typingTimer.stop();
    for (int chatId : changed)
        notifyTyping(chatId);
}

QString ChatModel::typingText(int chatId) const
{
    const auto it = _typing.constFind(chatId);
    if (it == _typing.constEnd() || it->isEmpty())
        return {};

    const auto chat = findById(chatId);
    if (chat && chat->type == Chat::Type::Direct)
        return tr("typing…");

    QList<int> ids = it->keys();
    std::sort(ids.begin(), ids.end());
    QStringList names;
    for (int id : ids) {
        const QString first = senderName(id).section(' ', 0, 0);
        names.append(first.isEmpty() ? tr("Someone") : first);
    }

    if (names.size() == 1)
        return tr("%1 is typing…").arg(names.first());
    if (names.size() == 2)
        return tr("%1, %2 are typing…").arg(names.at(0), names.at(1));
    return tr("%1 and %2 others are typing…").arg(names.first()).arg(names.size() - 1);
}

void ChatModel::notifyTyping(int chatId)
{
    for (int row = 0; row < _chats.size(); ++row)
        if (_chats[row].id == chatId) {
            emit dataChanged(index(row), index(row), {TypingRole});
            break;
        }
    emit typingChanged();
}

void ChatModel::onPresenceUpdated(const QSet<int> &userIds)
{
    for (int row = 0; row < _chats.size(); ++row)
        if (userIds.contains(_chats[row].peerId))
            emit dataChanged(index(row), index(row), {OnlineRole});

    if (userIds.contains(_currentChat.user.id))
        refreshCurrentChat();
}

void ChatModel::refreshCurrentChat()
{
    if (_currentChat.user.id < 0)
        return;

    const QString status = _userModel->statusText(_currentChat.user.id);
    const Profile p = _userTable->getProfile(_currentChat.user.id);
    const QDate d = QDate::fromString(p.birthday, Qt::ISODate);
    const QString birthday = d.isValid() ? d.toString("d MMMM yyyy") : QString();

    CurrentUser &u = _currentChat.user;
    if (u.lastSeen == status && u.about == p.about && u.birthday == birthday)
        return;

    u.lastSeen = status;
    u.about = p.about;
    u.birthday = birthday;
    emit currentChatChanged();
}

void ChatModel::setSelfId(int userId)
{
    if (_selfId == userId)
        return;
    _selfId = userId;
    if (!_chats.isEmpty())
        emit dataChanged(index(0), index(_chats.size() - 1), {IsOwnerRole});
}

void ChatModel::setPinned(int chatId, bool pinned)
{
    if (!_chatTable->setPinned(chatId, pinned))
        return;

    beginResetModel();
    _chats = _chatTable->findAll();
    endResetModel();
}

void ChatModel::onGroupRenamed(int chatId, const QString &name)
{
    _chatTable->rename(chatId, name);

    for (int row = 0; row < _chats.size(); ++row) {
        if (_chats[row].id != chatId)
            continue;
        _chats[row].name = name;
        emit dataChanged(index(row), index(row), {NameRole});
        break;
    }

    if (_currentChat.id == chatId) {
        _currentChat.name = name;
        emit currentChatChanged();
    }
}

void ChatModel::removeChat(int chatId)
{
    _typing.remove(chatId);
    for (int row = 0; row < _chats.size(); ++row) {
        if (_chats[row].id != chatId)
            continue;
        beginRemoveRows(QModelIndex(), row, row);
        _chats.removeAt(row);
        endRemoveRows();
        break;
    }
    _chatTable->remove(chatId);
    _readUpTo.remove(chatId);

    if (_currentChat.id == chatId) {
        _currentChat = {};
        _members.clear();
        _adminIds.clear();
        _description.clear();
        emit membersChanged();
        emit currentChatChanged();
        emit currentChatClosed();
    }
}

void ChatModel::onMembersLoaded(int chatId, int ownerId, const QList<User> &users, const QList<int> &adminIds, const QString &description, int selfId)
{
    _selfId = selfId;

    if (_currentChat.id != chatId)
        return;

    _currentChat.ownerId = ownerId;
    _adminIds = adminIds;
    _description = description;

    const bool selfIsOwner = selfId == ownerId;
    const bool selfIsAdmin = adminIds.contains(selfId);

    QVariantList list;
    for (const User &u : users) {
        QVariantMap m;
        m["id"] = u.id;
        m["name"] = u.name;
        m["login"] = u.login;
        const bool isOwner = (u.id == ownerId);
        const bool isAdmin = adminIds.contains(u.id);
        const bool isSelf = (u.id == selfId);
        m["isOwner"] = isOwner;
        m["isAdmin"] = isAdmin;
        m["isSelf"] = isSelf;
        m["canRemove"] = !isSelf && !isOwner && (selfIsOwner || (selfIsAdmin && !isAdmin));
        m["canChangeRole"] = selfIsOwner && !isSelf && !isOwner;
        m["avatarUrl"] = _avatarStorage->avatarUrlForUser(u.id, _userTable->avatarVersion(u.id));
        m["online"] = _userModel->isOnline(u.id);
        list.append(m);
    }
    _members = list;
    _currentChat.user.lastSeen = tr("%1 members").arg(users.size());

    emit membersChanged();
    emit senderNamesChanged();
    emit currentChatChanged();
}

void ChatModel::onMemberChanged(int chatId)
{
    if (_currentChat.id == chatId && _currentChat.isGroup)
        emit requestMembers(chatId);
}

void ChatModel::ensureUsers(const QList<int> &userIds)
{
    QList<int> missing;
    for (int id : userIds)
        if (id >= 0 && !missing.contains(id) && !_userTable->findById(id))
            missing.append(id);
    if (!missing.isEmpty())
        emit requestUsers(missing);
}

QVariantMap ChatModel::userInfo(int userId) const
{
    QVariantMap info;
    info["id"] = userId;

    const auto user = _userTable->findById(userId);
    if (!user)
        return info;

    const Profile profile = _userTable->getProfile(userId);
    const QDate birthday = QDate::fromString(profile.birthday, Qt::ISODate);

    info["name"] = user->name;
    info["login"] = user->login;
    info["status"] = _userModel->statusText(userId);
    info["online"] = _userModel->isOnline(userId);
    info["about"] = profile.about;
    info["birthday"] = birthday.isValid() ? birthday.toString("d MMMM yyyy") : QString();
    info["avatarUrl"] = _avatarStorage->avatarUrlForUser(userId, _userTable->avatarVersion(userId));
    return info;
}

void ChatModel::requestUserInfo(int userId)
{
    if (userId < 0)
        return;
    ensureUsers({userId});
    emit _userModel->requestProfile(userId);
}

QString ChatModel::senderName(int userId) const
{
    const auto user = _userTable->findById(userId);
    return user ? user->name : QString();
}
