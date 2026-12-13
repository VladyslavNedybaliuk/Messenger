#include "MessageHandler.hpp"
#include "Message.hpp"
#include "MessageTypes.hpp"

#include <QList>

MessageHandler::MessageHandler(MessageModel *messageModel,
                               MessageSearchModel *searchModel,
                               ChatModel *chatModel)
    : _messageModel(messageModel)
    , _searchModel(searchModel)
    , _chatModel(chatModel)
{}

void MessageHandler::handle(const QByteArray &payload)
{
    QDataStream in(payload);
    quint8 rawAction;
    in >> rawAction;

    Action action = static_cast<Action>(rawAction);
    switch (action) {
    case Action::MessagesLoaded: {
        QList<Message> messages;
        in >> messages;

        _messageModel->setMessages(messages);
        break;
    }
    case Action::MessagesPage: {
        int chatId = -1, kind = 0, limit = 0;
        QList<Message> messages;
        in >> chatId >> kind >> limit >> messages;

        _messageModel->onPage(chatId, kind, limit, messages);
        break;
    }
    case Action::ChatRead: {
        int chatId = -1, readUpTo = 0;
        in >> chatId >> readUpTo;

        _messageModel->onChatRead(chatId, readUpTo);
        break;
    }
    case Action::UserTyping: {
        int chatId = -1, userId = -1;
        in >> chatId >> userId;

        _chatModel->onUserTyping(chatId, userId);
        break;
    }
    case Action::MessagesFound: {
        QString query;
        QList<Message> messages;
        in >> query >> messages;

        _searchModel->setResults(query, messages);
        break;
    }
    case Action::MessageSent: {
        Message message;
        in >> message;

        _messageModel->messageSent(message);
        break;
    }
    case Action::NewMessage: {
        Message message;
        in >> message;

        _messageModel->newMessage(message);
        break;
    }
    case Action::Error: {
        QString error;
        in >> error;
        qDebug() << error;
        break;
    }
    default:
        break;
    }
}
