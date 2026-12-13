#include "ChatHandler.hpp"
#include "MessageTypes.hpp"

#include <QDebug>
#include <QList>

ChatHandler::ChatHandler(ErrorViewModel *errorViewModel,
                         ChatModel *chatModel,
                         SearchModel *searchModel,
                         SessionModel *sessionModel,
                         UserModel *userModel,
                         AvatarStorage *avatarStorage)
    : IHandler(errorViewModel)
    , _chatModel(chatModel)
    , _searchModel(searchModel)
    , _sessionModel(sessionModel)
    , _userModel(userModel)
    , _avatarStorage(avatarStorage)
{}

void ChatHandler::handle(const QByteArray &payload)
{
    QDataStream in(payload);
    quint8 rawAction;
    in >> rawAction;

    Action action = static_cast<Action>(rawAction);
    switch (action) {
    case Action::ChatsLoaded: {
        QList<Chat> chats;
        in >> chats;

        _chatModel->setSelfId(_sessionModel->user().id);
        _chatModel->setChats(chats);
        break;
    }
    case Action::ChatCreated: {
        Chat chat;
        in >> chat;

        _chatModel->setSelfId(_sessionModel->user().id);
        _chatModel->onChatCreated(chat);
        break;
    }
    case Action::GroupRenamed: {
        int chatId = -1;
        QString name;
        in >> chatId >> name;
        _chatModel->onGroupRenamed(chatId, name);
        break;
    }
    case Action::ChatDescriptionUpdated: {
        int chatId = -1;
        QString text;
        in >> chatId >> text;
        _chatModel->onMemberChanged(chatId);
        break;
    }
    case Action::MemberRoleChanged: {
        int chatId = -1, userId = -1, role = 0;
        in >> chatId >> userId >> role;
        _chatModel->onMemberChanged(chatId);
        break;
    }
    case Action::MemberAdded: {
        int chatId = -1, userId = -1;
        in >> chatId >> userId;
        _chatModel->ensureUsers({userId});
        _chatModel->onMemberChanged(chatId);
        break;
    }
    case Action::MemberRemoved: {
        int chatId = -1, userId = -1;
        in >> chatId >> userId;

        if (userId == _sessionModel->user().id)
            _chatModel->removeChat(chatId);
        else
            _chatModel->onMemberChanged(chatId);
        break;
    }
    case Action::ChatMembersLoaded: {
        int chatId = -1, ownerId = -1;
        QList<User> users;
        QList<int> adminIds;
        QString description;
        in >> chatId >> ownerId >> users >> adminIds >> description;

        _userModel->usersLoaded(users);
        _chatModel->onMembersLoaded(chatId, ownerId, users, adminIds, description, _sessionModel->user().id);
        break;
    }
    case Action::ChatAvatarUpdated: {
        int chatId = -1;
        qint64 version = 0;
        in >> chatId >> version;
        _chatModel->onChatAvatarUpdated(chatId, version);
        break;
    }
    case Action::ChatAvatarData: {
        int chatId;
        qint64 version = 0;
        QByteArray bytes;

        in >> chatId >> version >> bytes;

        const QString path = _avatarStorage->chatPath(chatId, version);
        if (_avatarStorage->save(path, bytes)) {
            _avatarStorage->removeOldChat(chatId, path);
            _chatModel->setChatAvatarReady(chatId, version);
            _searchModel->setChatAvatarReady(chatId);
        }
        break;
    }

    default:
        break;
    }
}
