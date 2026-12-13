#include "UserHandler.hpp"
#include "MessageTypes.hpp"
#include "PresenceEntry.hpp"
#include "Profile.hpp"

#include <QDebug>

UserHandler::UserHandler(ErrorViewModel *errorViewModel,
                         SessionModel *sessionModel,
                         ChatModel *chatModel,
                         UserModel *userModel,
                         SearchModel *searchModel,
                         AvatarStorage *avatarStorage)
    : IHandler(errorViewModel)
    , _sessionModel(sessionModel)
    , _chatModel(chatModel)
    , _userModel(userModel)
    , _searchModel(searchModel)
    , _avatarStorage(avatarStorage)
{}

void UserHandler::handle(const QByteArray &payload)
{
    QDataStream in(payload);
    quint8 rawAction;
    in >> rawAction;

    Action action = static_cast<Action>(rawAction);
    switch (action) {
    case Action::UsersLoaded: {
        QList<User> users;
        in >> users;

        _userModel->usersLoaded(users);
        break;
    }
    case Action::AvatarUpdated: {
        qint64 version;
        in >> version;

        _sessionModel->avatarUploaded(version);
        break;
    }
    case Action::AvatarData: {
        int userId;
        qint64 version;
        QByteArray bytes;
        in >> userId >> version >> bytes;

        const QString path = _avatarStorage->userPath(userId, version);
        if (!_avatarStorage->save(path, bytes)) {
            qWarning() << "failed to save avatar" << path;
            break;
        }
        _avatarStorage->removeOldUser(userId, path);

        if (userId == _sessionModel->user().id)
            _sessionModel->setAvatar(path, version);

        _chatModel->setUserAvatarReady(userId, version);
        _searchModel->setUserAvatarReady(userId, version);
        break;
    }
    case Action::PresenceChanged: {
        int userId;
        bool online;
        qint64 lastSeen;
        in >> userId >> online >> lastSeen;

        _userModel->onPresenceChanged(userId, online, lastSeen);
        break;
    }

    case Action::PresenceSnapshot: {
        QList<PresenceEntry> entries;
        in >> entries;
        _userModel->onSnapshot(entries);
        break;
    }

    case Action::PresenceInfo: {
        QList<PresenceEntry> entries;
        in >> entries;
        _userModel->onPresenceInfo(entries);
        break;
    }

    case Action::ProfileLoaded: {
        Profile profile;
        in >> profile;
        if (profile.userId == _sessionModel->profile().value("id").toInt())
            _sessionModel->setProfile(profile.birthday, profile.about);
        else
            _userModel->onProfileLoaded(profile);
        break;
    }
    case Action::ProfileUpdated: {
        Profile profile;
        in >> profile;
        _sessionModel->setProfile(profile.birthday, profile.about);
        break;
    }

    case Action::Error: {
        QString error;
        in >> error;

        qDebug() << error;
        _errorService->report(error);
        break;
    }

    default:
        break;
    }
}
