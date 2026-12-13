#pragma once

#include "../database/MessageTable.hpp"
#include "../models/ChatModel.hpp"
#include "Message.hpp"
#include "SessionModel.hpp"

#include <QAbstractListModel>
#include <QHash>
#include <QList>

#include <functional>

class MessageModel : public QAbstractListModel
{
    Q_OBJECT

    Q_PROPERTY(bool hasMoreOlder READ hasMoreOlder NOTIFY pagingChanged)
    Q_PROPERTY(bool hasMoreNewer READ hasMoreNewer NOTIFY pagingChanged)

public:
    static constexpr int kPageSize = 30;
    static constexpr int kAroundSize = 20;

    enum Roles {
        IdRole = Qt::UserRole + 1,
        OutgoingRole,
        ContentRole,
        TypeRole,
        TimeRole,
        DateRole,
        ShowDateRole,
        StatusRole,
        SenderNameRole,
        ShowSenderRole,
        ReplyToIdRole,
        ReplyTextRole,
        ReplySenderRole,
        ReadRole
    };

    explicit MessageModel(MessageTable *messageTable,
                          SessionModel *sessionModel,
                          ChatModel *chatModel,
                          QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    bool hasMoreOlder() const { return _hasMoreOlder; }
    bool hasMoreNewer() const { return _hasMoreNewer; }
    int currentChatId() const { return _chatId; }

    QString getMessage(const int chatId, const int messageId);
    QList<Message> getMessages(int chatId);
    void setMessages(const QList<Message> &messages);
    void onPage(int chatId, int kind, int limit, const QList<Message> &page);
    void onChatRead(int chatId, int readUpTo);
    void messageSent(Message &message);
    void newMessage(Message &message);
    int appendPending(int chatId, const QString &content, int replyToId = -1);

    void showChat(int chatId);
    void showAround(int chatId, int messageId);
    void refreshLatest();
    void loadOlder();
    void loadNewer();
    int indexOfMessage(int serverId) const;
    void clear();
    void setViewingCheck(std::function<bool()> check);
    void onViewingChanged();

signals:
    void pagingChanged();
    void pageRequested(int chatId, int beforeId, int afterId, int limit);
    void markReadRequested(int chatId, int upToId);
    void requestMessages(const QList<int> &ids);
    void windowReset();
    void lastRowAppended(bool outgoing);
    void olderLoaded(int count);
    void pageLoaded();
    void scrollToServerId(int serverId);
    void incomingMessage(int chatId, int senderId, const QString &content);

private:
    struct ReplyInfo
    {
        bool found = false;
        QString text;
        int senderId = -1;
    };

    void ensureSenderNames(const QList<Message> &messages);
    void requestMissingReplies(const QList<Message> &messages);
    ReplyInfo replyInfo(const Message &m) const;
    void invalidateReplies();
    void applyLatest(const QList<Message> &fresh);
    void markReadUpToLast();
    bool viewing() const;
    int firstServerId() const;
    int lastServerId() const;
    static qint64 keyOf(const Message &m);

private:
    MessageTable *_messageTable;
    SessionModel *_sessionModel;
    ChatModel *_chatModel;

    QList<Message> _messages;
    mutable QHash<int, ReplyInfo> _replyCache;

    int _chatId = -1;
    bool _hasMoreOlder = false;
    bool _hasMoreNewer = false;
    bool _loadingOlder = false;
    bool _loadingNewer = false;
    int _aroundTarget = -1;
    int _aroundPending = 0;
    std::function<bool()> _viewingCheck;
};
