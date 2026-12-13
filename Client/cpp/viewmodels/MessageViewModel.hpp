#pragma once

#include "../models/MessageModel.hpp"
#include "../models/MessageSearchModel.hpp"
#include "../services/MessageService.hpp"

#include <QObject>

class MessageViewModel : public QObject
{
    Q_OBJECT

    Q_PROPERTY(MessageModel *messages READ messages CONSTANT)
    Q_PROPERTY(MessageSearchModel *searchResults READ searchResults CONSTANT)

public:
    explicit MessageViewModel(MessageModel *messageModel,
                              MessageService *messageService,
                              MessageSearchModel *searchModel,
                              QObject *parent = nullptr);

    MessageModel *messages() const { return _messageModel; }
    MessageSearchModel *searchResults() const { return _searchModel; }

    Q_INVOKABLE void sendMessage(const QString &text, int replyToId = -1);
    Q_INVOKABLE void loadOlder() { _messageModel->loadOlder(); }
    Q_INVOKABLE void loadNewer() { _messageModel->loadNewer(); }
    Q_INVOKABLE void goToLatest();
    Q_INVOKABLE int indexOfMessage(int serverId) const { return _messageModel->indexOfMessage(serverId); }
    Q_INVOKABLE void jumpToMessage(int chatId, int messageId);
    Q_INVOKABLE void forwardMessage(int chatId, const QString &text);
    Q_INVOKABLE void searchMessages(const QString &query, int chatId);
    Q_INVOKABLE void clearSearch() { _searchModel->clear(); }
    Q_INVOKABLE void userTyping() { _messageService->notifyTyping(); }

private:
    MessageModel *_messageModel;
    MessageService *_messageService;
    MessageSearchModel *_searchModel;
};
