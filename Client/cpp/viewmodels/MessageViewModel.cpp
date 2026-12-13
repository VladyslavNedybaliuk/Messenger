#include "MessageViewModel.hpp"

#include <QDebug>

MessageViewModel::MessageViewModel(MessageModel *messageModel,
                                   MessageService *messageService,
                                   MessageSearchModel *searchModel,
                                   QObject *parent)
    : QObject(parent)
    , _messageModel(messageModel)
    , _messageService(messageService)
    , _searchModel(searchModel)
{}

void MessageViewModel::sendMessage(const QString &text, int replyToId)
{
    if (text.trimmed().isEmpty())
        return;
    _messageService->sendMessage(text, replyToId);
}

void MessageViewModel::goToLatest()
{
    _messageService->getChatMessages(_messageModel->currentChatId());
}

void MessageViewModel::jumpToMessage(int chatId, int messageId)
{
    _messageService->jumpToMessage(chatId, messageId);
}

void MessageViewModel::forwardMessage(int chatId, const QString &text)
{
    _messageService->forwardMessage(chatId, text);
}

void MessageViewModel::searchMessages(const QString &query, int chatId)
{
    const QString trimmed = query.trimmed();
    if (trimmed.isEmpty()) {
        _searchModel->clear();
        return;
    }
    _searchModel->expect(trimmed);
    _messageService->searchMessages(trimmed, chatId);
}
