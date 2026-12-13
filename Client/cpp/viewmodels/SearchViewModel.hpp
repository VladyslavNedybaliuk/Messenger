#pragma once

#include "../models/SearchModel.hpp"
#include "../services/MessageService.hpp"
#include "../services/SearchService.hpp"

#include <QObject>
#include <QVariantList>

class SearchViewModel : public QObject
{
    Q_OBJECT

    Q_PROPERTY(SearchModel *searchReults READ searchReults CONSTANT)

public:
    explicit SearchViewModel(SearchService *searchService,
                             SearchModel *searchModel,
                             ChatModel *chatModel,
                             MessageModel *messageModel,
                             MessageService *messageService,
                             QObject *parent = nullptr);

    Q_INVOKABLE void search(const QString &query);
    Q_INVOKABLE void openChatById(int chatId);
    Q_INVOKABLE void openChatByUser(int userId);

    SearchModel *searchReults() const { return _searchModel; }

signals:
    void resultsChanged();

private:
    SearchService *_searchService;
    SearchModel *_searchModel;
    ChatModel *_chatModel;
    MessageModel *_messageModel;
    MessageService *_messageService;
};
