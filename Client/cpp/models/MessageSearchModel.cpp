#include "MessageSearchModel.hpp"

#include <QDateTime>

MessageSearchModel::MessageSearchModel(ChatModel *chatModel,
                                       SessionModel *sessionModel,
                                       QObject *parent)
    : QAbstractListModel(parent)
    , _chatModel(chatModel)
    , _sessionModel(sessionModel)
{}

int MessageSearchModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : _items.size();
}

QVariant MessageSearchModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= _items.size())
        return {};

    const Message &m = _items.at(index.row());
    switch (role) {
    case MessageIdRole:
        return m.serverId;
    case ChatIdRole:
        return m.chatId;
    case ChatNameRole: {
        const auto chat = _chatModel->findById(m.chatId);
        return chat ? chat->name : tr("Chat");
    }
    case SenderRole:
        return m.senderId == _sessionModel->user().id ? tr("You")
                                                      : _chatModel->senderName(m.senderId);
    case ContentRole:
        return m.content;
    case TimeRole:
        return QDateTime::fromSecsSinceEpoch(m.createdAt).toLocalTime().toString("d MMM, HH:mm");
    case SnippetRole:
        return snippet(m.content, _query);
    case AvatarUrlRole:
        return _chatModel->avatarUrlFor(m.chatId);
    case IsOwnRole:
        return m.senderId == _sessionModel->user().id;
    }
    return {};
}

QHash<int, QByteArray> MessageSearchModel::roleNames() const
{
    return {
        {MessageIdRole, "messageId"},
        {ChatIdRole, "chatId"},
        {ChatNameRole, "chatName"},
        {SenderRole, "sender"},
        {ContentRole, "content"},
        {TimeRole, "time"},
        {SnippetRole, "snippet"},
        {AvatarUrlRole, "avatarUrl"},
        {IsOwnRole, "isOwn"},
    };
}

QString MessageSearchModel::snippet(const QString &content, const QString &query)
{
    constexpr int kBefore = 28;
    constexpr int kAfter = 110;

    const QString text = content.simplified();
    const QString needle = query.trimmed();
    const int first = needle.isEmpty() ? -1 : text.indexOf(needle, 0, Qt::CaseInsensitive);

    int start = 0;
    int end = qMin(int(text.size()), kBefore + kAfter);
    if (first >= 0) {
        start = qMax(0, first - kBefore);
        end = qMin(int(text.size()), first + needle.size() + kAfter);
    }

    QString out;
    if (start > 0)
        out += QChar(0x2026);

    int pos = start;
    while (pos < end) {
        const int hit = first >= 0 ? text.indexOf(needle, pos, Qt::CaseInsensitive) : -1;
        if (hit < 0 || hit >= end) {
            out += text.mid(pos, end - pos).toHtmlEscaped();
            break;
        }
        out += text.mid(pos, hit - pos).toHtmlEscaped();
        out += kMarkStart + text.mid(hit, needle.size()).toHtmlEscaped() + kMarkEnd;
        pos = hit + needle.size();
    }

    if (end < text.size())
        out += QChar(0x2026);
    return out;
}

void MessageSearchModel::expect(const QString &query)
{
    _query = query.trimmed();
    emit queryChanged();
}

void MessageSearchModel::setResults(const QString &query, const QList<Message> &items)
{
    if (query.trimmed() != _query)
        return;

    beginResetModel();
    _items = items;
    endResetModel();
    emit countChanged();

    QList<int> userIds;
    for (const Message &m : items)
        userIds.append(m.senderId);
    _chatModel->ensureUsers(userIds);
}

void MessageSearchModel::clear()
{
    _query.clear();
    emit queryChanged();

    if (_items.isEmpty())
        return;
    beginResetModel();
    _items.clear();
    endResetModel();
    emit countChanged();
}
