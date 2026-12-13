#include "MessageService.hpp"

#include <QJsonDocument>
#include <QJsonObject>

MessageService::MessageService(Client *client,
                               ChatModel *chatModel,
                               MessageModel *messageModel,
                               QObject *parent)
    : QObject(parent)
    , _client(client)
    , _chatModel(chatModel)
    , _messageModel(messageModel)
{
    connect(_chatModel, &ChatModel::requestMessages, this, &MessageService::requestMessages);
    connect(_messageModel, &MessageModel::requestMessages, this, &MessageService::requestMessages);
    connect(_messageModel, &MessageModel::pageRequested, this, &MessageService::requestPage);
    connect(_messageModel, &MessageModel::markReadRequested, this, &MessageService::sendMarkRead);
    connect(_chatModel, &ChatModel::chatsReloaded, _messageModel, &MessageModel::refreshLatest);
}

void MessageService::getChatMessages(int chatId)
{
    _messageModel->showChat(chatId);
}

void MessageService::requestPage(int chatId, int beforeId, int afterId, int limit)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::GetChatMessages << chatId << beforeId << afterId << limit;

    _client->sendMessage(MessageType::Message, payload);
}

void MessageService::notifyTyping()
{
    constexpr qint64 kIntervalMs = 3000;
    const int chatId = _chatModel->currentChat().id;
    if (chatId <= 0)
        return;
    if (chatId == _typingChat && _typingTimer.isValid() && _typingTimer.elapsed() < kIntervalMs)
        return;

    _typingChat = chatId;
    _typingTimer.restart();

    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::Typing << chatId;
    _client->sendMessage(MessageType::Message, payload);
}

void MessageService::sendMarkRead(int chatId, int upToId)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::MarkRead << chatId << upToId;

    _client->sendMessage(MessageType::Message, payload);
}

void MessageService::searchMessages(const QString &query, int chatId)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::SearchMessages << query.trimmed() << chatId;

    _client->sendMessage(MessageType::Message, payload);
}

void MessageService::jumpToMessage(int chatId, int messageId)
{
    if (_chatModel->currentChat().id != chatId)
        _chatModel->openChatById(chatId);
    _messageModel->showAround(chatId, messageId);
}

void MessageService::forwardMessage(int chatId, const QString &text)
{
    if (text.trimmed().isEmpty())
        return;
    _chatModel->openChatById(chatId);
    getChatMessages(chatId);
    sendMessage(tr("Forwarded message:") + "\n" + text);
}

void MessageService::sendMessage(const QString &text, int replyToId)
{
    const int chatId = _chatModel->currentChat().id;

    Message message;
    message.localId = _messageModel->appendPending(chatId, text, chatId != -1 ? replyToId : -1);
    message.content = text;
    message.replyToId = chatId != -1 ? replyToId : -1;

    if (_chatModel->currentChat().id != -1) {
        message.chatId = _chatModel->currentChat().id;
        sendMessageToChat(message);
    } else
        sendMessageToUser(_chatModel->currentChat().user.id, message);
}

void MessageService::sendMessageToChat(Message &message)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::SendMessageToChat << message;
    _client->sendMessage(MessageType::Message, payload);
}

void MessageService::sendMessageToUser(int userId, const Message &message)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::SendMessageToUser << userId << message;
    _client->sendMessage(MessageType::Message, payload);
}

void MessageService::requestMessages(const QList<int> &ids)
{
    if (ids.isEmpty())
        return;

    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::GetMessages << ids;

    _client->sendMessage(MessageType::Message, payload);
}
