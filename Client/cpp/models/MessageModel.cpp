#include "MessageModel.hpp"

MessageModel::MessageModel(MessageTable *messageTable,
                           SessionModel *sessionModel,
                           ChatModel *chatModel,
                           QObject *parent)
    : QAbstractListModel(parent)
    , _messageTable(messageTable)
    , _sessionModel(sessionModel)
    , _chatModel(chatModel)
{
    connect(_chatModel, &ChatModel::senderNamesChanged, this, [this] {
        if (_messages.isEmpty())
            return;
        invalidateReplies();
        emit dataChanged(index(0),
                         index(_messages.size() - 1),
                         {SenderNameRole, ShowSenderRole, ReplySenderRole});
    });

    connect(_chatModel, &ChatModel::readChanged, this, [this](int chatId) {
        if (chatId == _chatId && !_messages.isEmpty())
            emit dataChanged(index(0), index(_messages.size() - 1), {ReadRole});
    });
}

int MessageModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : _messages.size();
}

qint64 MessageModel::keyOf(const Message &m)
{
    return m.serverId > 0 ? m.serverId : -static_cast<qint64>(m.localId) - 1;
}

int MessageModel::firstServerId() const
{
    for (const Message &m : _messages)
        if (m.serverId > 0)
            return m.serverId;
    return -1;
}

int MessageModel::lastServerId() const
{
    for (int i = _messages.size() - 1; i >= 0; --i)
        if (_messages.at(i).serverId > 0)
            return _messages.at(i).serverId;
    return -1;
}

int MessageModel::indexOfMessage(int serverId) const
{
    for (int i = 0; i < _messages.size(); ++i)
        if (_messages.at(i).serverId == serverId)
            return i;
    return -1;
}

MessageModel::ReplyInfo MessageModel::replyInfo(const Message &m) const
{
    if (m.replyToId <= 0)
        return {};

    const auto cached = _replyCache.constFind(m.replyToId);
    if (cached != _replyCache.constEnd())
        return cached.value();

    const Message original = _messageTable->findByServerId(m.chatId, m.replyToId);
    if (original.serverId == -1)
        return {};

    ReplyInfo info;
    info.found = true;
    info.text = original.content;
    info.senderId = original.senderId;
    _replyCache.insert(m.replyToId, info);
    return info;
}

void MessageModel::invalidateReplies()
{
    _replyCache.clear();
}

QVariant MessageModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= _messages.size())
        return {};

    const Message &m = _messages.at(index.row());
    switch (role) {
    case IdRole:
        return m.serverId;
    case OutgoingRole:
        return m.senderId == _sessionModel->user().id;
    case ContentRole:
        return m.content;
    case TypeRole:
        return static_cast<int>(m.type);
    case TimeRole:
        return m.createdAt > 0
                   ? QDateTime::fromSecsSinceEpoch(m.createdAt).toLocalTime().toString("HH:mm")
                   : QString();
    case DateRole: {
        const QDate date = QDateTime::fromSecsSinceEpoch(m.createdAt).toLocalTime().date();
        const QDate today = QDate::currentDate();
        if (date == today)
            return tr("Today");
        if (date == today.addDays(-1))
            return tr("Yesterday");
        return date.toString("d MMMM");
    }
    case ShowDateRole: {
        if (index.row() == 0)
            return true;
        const QDate current = QDateTime::fromSecsSinceEpoch(m.createdAt).toLocalTime().date();
        const QDate previous = QDateTime::fromSecsSinceEpoch(_messages.at(index.row() - 1).createdAt)
                                   .toLocalTime()
                                   .date();
        return current != previous;
    }
    case StatusRole:
        return static_cast<int>(m.status);
    case SenderNameRole:
        return _chatModel->senderName(m.senderId);
    case ShowSenderRole: {
        if (m.type == Message::Type::System || !_chatModel->currentChat().isGroup
            || m.senderId == _sessionModel->user().id)
            return false;
        return index.row() == 0 || _messages.at(index.row() - 1).senderId != m.senderId;
    }
    case ReadRole:
        return m.senderId == _sessionModel->user().id && m.serverId > 0
               && m.serverId <= _chatModel->readUpTo(m.chatId);
    case ReplyToIdRole:
        return m.replyToId;
    case ReplyTextRole: {
        if (m.replyToId <= 0)
            return QString();
        const ReplyInfo info = replyInfo(m);
        return info.found ? info.text : tr("Original message");
    }
    case ReplySenderRole: {
        const ReplyInfo info = replyInfo(m);
        if (!info.found)
            return QString();
        return info.senderId == _sessionModel->user().id ? tr("You")
                                                         : _chatModel->senderName(info.senderId);
    }
    }
    return {};
}

QHash<int, QByteArray> MessageModel::roleNames() const
{
    return {
        {IdRole, "messageId"},
        {OutgoingRole, "outgoing"},
        {TypeRole, "type"},
        {ContentRole, "content"},
        {TimeRole, "time"},
        {DateRole, "date"},
        {ShowDateRole, "showDate"},
        {StatusRole, "status"},
        {SenderNameRole, "senderName"},
        {ShowSenderRole, "showSender"},
        {ReplyToIdRole, "replyToId"},
        {ReplyTextRole, "replyText"},
        {ReplySenderRole, "replySender"},
        {ReadRole, "read"},
    };
}

QString MessageModel::getMessage(const int chatId, const int messageId)
{
    Message m = _messageTable->findByServerId(chatId, messageId);

    return m.content;
}

QList<Message> MessageModel::getMessages(int chatId)
{
    return _messageTable->findByChatId(chatId);
}

void MessageModel::setMessages(const QList<Message> &messages)
{
    if (messages.isEmpty())
        return;

    _messageTable->upsertMany(messages);

    for (const Message &m : messages)
        _chatModel->updateLastMessageId(m.chatId, m.serverId);

    if (!_messages.isEmpty()) {
        invalidateReplies();
        emit dataChanged(index(0), index(_messages.size() - 1), {ReplyTextRole, ReplySenderRole});
    }
}

void MessageModel::onPage(int chatId, int kind, int limit, const QList<Message> &page)
{
    if (!page.isEmpty()) {
        _messageTable->upsertMany(page);
        for (const Message &m : page)
            _chatModel->updateLastMessageId(m.chatId, m.serverId);
    }

    if (chatId != _chatId || chatId != _chatModel->currentChat().id)
        return;

    switch (kind) {
    case 0: {
        _loadingOlder = false;
        _hasMoreOlder = page.size() >= limit;
        _hasMoreNewer = false;

        applyLatest(_messageTable->findByChatId(chatId,
                                                qMax(kPageSize, int(_messages.size() + page.size()))));

        if (viewing())
            _chatModel->clearUnread(chatId);
        markReadUpToLast();
        break;
    }
    case 1: {
        _loadingOlder = false;

        const int first = firstServerId();
        QList<Message> older;
        for (const Message &m : page)
            if (first < 0 || m.serverId < first)
                older.append(m);

        _hasMoreOlder = page.size() >= limit;
        if (!older.isEmpty()) {
            const bool hadRows = !_messages.isEmpty();
            beginInsertRows(QModelIndex(), 0, older.size() - 1);
            for (int i = 0; i < older.size(); ++i)
                _messages.insert(i, older.at(i));
            endInsertRows();

            if (hadRows) {
                const QModelIndex boundary = index(older.size());
                emit dataChanged(boundary, boundary, {ShowDateRole, ShowSenderRole});
            }
            ensureSenderNames(older);
            requestMissingReplies(older);
            if (hadRows && _aroundTarget < 0)
                emit olderLoaded(older.size());
        }
        if (_aroundTarget > 0 && --_aroundPending <= 0) {
            _loadingNewer = false;
            emit scrollToServerId(_aroundTarget);
            _aroundTarget = -1;
        }
        emit pagingChanged();
        break;
    }
    case 2: {
        _loadingNewer = false;

        const int last = lastServerId();
        QList<Message> newer;
        for (const Message &m : page)
            if (last < 0 || m.serverId > last)
                newer.append(m);

        _hasMoreNewer = page.size() >= limit;
        if (!newer.isEmpty()) {
            const int row = _messages.size();
            beginInsertRows(QModelIndex(), row, row + newer.size() - 1);
            _messages.append(newer);
            endInsertRows();
            ensureSenderNames(newer);
            requestMissingReplies(newer);
        }
        if (!_hasMoreNewer)
            markReadUpToLast();
        if (_aroundTarget > 0 && --_aroundPending <= 0) {
            _loadingOlder = false;
            emit scrollToServerId(_aroundTarget);
            _aroundTarget = -1;
        }
        emit pagingChanged();
        break;
    }
    }
    emit pageLoaded();
}

void MessageModel::onChatRead(int chatId, int readUpTo)
{
    _chatModel->setReadUpTo(chatId, readUpTo);
}

void MessageModel::applyLatest(const QList<Message> &fresh)
{
    int start = -1;
    if (!_messages.isEmpty()) {
        for (int i = 0; i < fresh.size(); ++i) {
            if (keyOf(fresh.at(i)) == keyOf(_messages.first())) {
                start = i;
                break;
            }
        }
    }

    bool aligned = start >= 0 && fresh.size() - start >= _messages.size();
    for (int i = 0; aligned && i < _messages.size(); ++i)
        aligned = keyOf(fresh.at(start + i)) == keyOf(_messages.at(i));

    if (aligned) {
        const int row = _messages.size();
        const QList<Message> window = fresh.mid(start);
        const QList<Message> tail = window.mid(row);

        invalidateReplies();
        if (tail.isEmpty()) {
            _messages = window;
        } else {
            beginInsertRows(QModelIndex(), row, window.size() - 1);
            _messages = window;
            endInsertRows();
            ensureSenderNames(tail);
            requestMissingReplies(tail);
            emit lastRowAppended(false);
        }
        if (row > 0)
            emit dataChanged(index(0), index(row - 1));
        emit pagingChanged();
        return;
    }

    beginResetModel();
    _messages = fresh;
    invalidateReplies();
    endResetModel();
    ensureSenderNames(_messages);
    requestMissingReplies(_messages);
    emit windowReset();
    emit pagingChanged();
}

bool MessageModel::viewing() const
{
    return !_viewingCheck || _viewingCheck();
}

void MessageModel::setViewingCheck(std::function<bool()> check)
{
    _viewingCheck = std::move(check);
}

void MessageModel::onViewingChanged()
{
    if (_chatId < 0 || _chatId != _chatModel->currentChat().id || !viewing())
        return;
    _chatModel->clearUnread(_chatId);
    if (!_hasMoreNewer)
        markReadUpToLast();
}

void MessageModel::markReadUpToLast()
{
    if (!viewing())
        return;
    const int last = lastServerId();
    if (last > 0 && _chatId >= 0)
        emit markReadRequested(_chatId, last);
}

int MessageModel::appendPending(int chatId, const QString &content, int replyToId)
{
    if (_hasMoreNewer && chatId >= 0)
        showChat(chatId);

    const int localId = _messageTable->insertPending(chatId,
                                                     _sessionModel->user().id,
                                                     content,
                                                     replyToId);
    if (localId < 0)
        return -1;

    Message message;
    message.localId = localId;
    message.chatId = chatId;
    message.senderId = _sessionModel->user().id;
    message.content = content;
    message.type = Message::Type::Text;
    message.status = Message::Status::Sending;
    message.createdAt = QDateTime::currentSecsSinceEpoch();
    message.replyToId = replyToId;

    beginInsertRows(QModelIndex(), _messages.size(), _messages.size());
    _messages.append(message);
    endInsertRows();
    emit lastRowAppended(true);

    return localId;
}

void MessageModel::messageSent(Message &message)
{
    _messageTable->markSent(message);
    _chatModel->updateLastMessageId(message.chatId, message.serverId);

    if (_chatId < 0 && _chatModel->currentChat().id == message.chatId)
        _chatId = message.chatId;

    if (_chatModel->currentChat().id == message.chatId)
        for (int i = 0; i < _messages.size(); ++i) {
            if (_messages[i].localId == message.localId) {
                _messages[i].chatId = message.chatId;
                _messages[i].serverId = message.serverId;
                _messages[i].status = Message::Status::Sent;
                _messages[i].createdAt = message.createdAt;

                emit dataChanged(index(i), index(i), {IdRole, StatusRole, ShowDateRole});

                return;
            }
        }
}

void MessageModel::newMessage(Message &message)
{
    const bool isNew = _messageTable->findByServerId(message.chatId, message.serverId).serverId == -1;
    _messageTable->upsert(message);
    _chatModel->updateLastMessageId(message.chatId, message.serverId);

    const bool mine = message.senderId == _sessionModel->user().id;
    const bool service = message.type == Message::Type::System;
    if (isNew && !mine && !service)
        emit incomingMessage(message.chatId, message.senderId, message.content);

    if (_chatModel->currentChat().id != message.chatId) {
        if (!mine && !service)
            _chatModel->incrementUnread(message.chatId);
        return;
    }

    if (isNew && !mine && !service && !viewing())
        _chatModel->incrementUnread(message.chatId);

    if (_hasMoreNewer || indexOfMessage(message.serverId) >= 0)
        return;

    const int row = _messages.size();
    beginInsertRows(QModelIndex(), row, row);
    _messages.append(message);
    endInsertRows();
    ensureSenderNames({message});
    requestMissingReplies({message});
    emit lastRowAppended(mine);

    if (!mine && viewing())
        emit markReadRequested(message.chatId, message.serverId);
}

void MessageModel::ensureSenderNames(const QList<Message> &messages)
{
    if (!_chatModel->currentChat().isGroup)
        return;
    QList<int> ids;
    for (const Message &m : messages)
        ids.append(m.senderId);
    _chatModel->ensureUsers(ids);
}

void MessageModel::requestMissingReplies(const QList<Message> &messages)
{
    QList<int> missing;
    for (const Message &m : messages) {
        if (m.replyToId <= 0 || missing.contains(m.replyToId))
            continue;
        if (_messageTable->findByServerId(m.chatId, m.replyToId).serverId == -1)
            missing.append(m.replyToId);
    }
    if (!missing.isEmpty())
        emit requestMessages(missing);
}

void MessageModel::showChat(int chatId)
{
    _chatId = chatId;
    _loadingOlder = false;
    _loadingNewer = false;
    _hasMoreOlder = true;
    _hasMoreNewer = false;
    _aroundTarget = -1;
    _aroundPending = 0;

    beginResetModel();
    _messages = _messageTable->findByChatId(chatId, kPageSize);
    invalidateReplies();
    endResetModel();

    ensureSenderNames(_messages);
    requestMissingReplies(_messages);
    emit pagingChanged();
    emit windowReset();

    emit pageRequested(chatId, 0, 0, kPageSize);
}

void MessageModel::refreshLatest()
{
    const int chatId = _chatModel->currentChat().id;
    if (chatId < 0 || chatId != _chatId || _hasMoreNewer)
        return;
    emit pageRequested(chatId, 0, 0, kPageSize);
}

void MessageModel::showAround(int chatId, int messageId)
{
    if (chatId == _chatId && indexOfMessage(messageId) >= 0) {
        emit scrollToServerId(messageId);
        return;
    }

    _chatId = chatId;
    _hasMoreOlder = true;
    _hasMoreNewer = true;
    _loadingOlder = true;
    _loadingNewer = true;
    _aroundTarget = messageId;
    _aroundPending = 2;

    beginResetModel();
    _messages.clear();
    invalidateReplies();
    endResetModel();
    emit pagingChanged();

    emit pageRequested(chatId, messageId + 1, 0, kAroundSize);
    emit pageRequested(chatId, 0, messageId, kAroundSize);
}

void MessageModel::loadOlder()
{
    if (!_hasMoreOlder || _loadingOlder || _chatId < 0 || _messages.isEmpty())
        return;

    const int first = firstServerId();
    if (first <= 0)
        return;

    _loadingOlder = true;
    emit pageRequested(_chatId, first, 0, kPageSize);
}

void MessageModel::loadNewer()
{
    if (!_hasMoreNewer || _loadingNewer || _chatId < 0 || _messages.isEmpty())
        return;

    const int last = lastServerId();
    if (last <= 0)
        return;

    _loadingNewer = true;
    emit pageRequested(_chatId, 0, last, kPageSize);
}

void MessageModel::clear()
{
    _chatId = -1;
    _hasMoreOlder = false;
    _hasMoreNewer = false;
    _loadingOlder = false;
    _loadingNewer = false;
    _aroundTarget = -1;
    emit pagingChanged();

    if (_messages.isEmpty())
        return;
    beginResetModel();
    _messages.clear();
    invalidateReplies();
    endResetModel();
}
