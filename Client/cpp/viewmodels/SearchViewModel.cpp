#include <QVariantMap>

#include "SearchViewModel.hpp"

SearchViewModel::SearchViewModel(SearchService *searchService,
                                 SearchModel *searchModel,
                                 ChatModel *chatModel,
                                 MessageModel *messageModel,
                                 MessageService *messageService,
                                 QObject *parent)
    : QObject(parent)
    , _searchService(searchService)
    , _searchModel(searchModel)
    , _chatModel(chatModel)
    , _messageModel(messageModel)
    , _messageService(messageService)
{}

void SearchViewModel::search(const QString &query)
{
    _searchService->search(query);
}

void SearchViewModel::openChatById(int chatId)
{
    _chatModel->openChatById(chatId);
    _messageService->getChatMessages(chatId);
}

void SearchViewModel::openChatByUser(int userId)
{
    _messageModel->clear();
    if (auto chat = _chatModel->findDirectWith(userId)) {
        openChatById(chat->id);
    } else {
        const auto user = _searchModel->userById(userId);
        if (user)
            _chatModel->openChatByUser(*user);
    }
}
