#include "UserHandler.hpp"
#include "ResponseBuilder.hpp"

UserHandler::UserHandler(UserService *userService)
    : _userService(userService)
{}

HandlerResult UserHandler::handle(const QByteArray &payload, int sessionUserId)
{

    QDataStream in(payload);
    quint8 rawAction;
    in >> rawAction;

    Action action = static_cast<Action>(rawAction);

    switch (action) {
    case Action::GetUsers: {
        qDebug() << "GetUsers";

        QList<int> ids;
        in >> ids;

        const QSet<int> unique(ids.begin(), ids.end());
        if (unique.isEmpty() || unique.size() > 200)
            return ResponseBuilder::error(MessageType::User, "Invalid ids count");

        const QList<User> users = _userService->getByIds(unique.values());

        return ResponseBuilder::success(MessageType::User, Action::UsersLoaded, users);
    }
    case Action::SetProfileAvatar: {
        qDebug() << "SetProfileAvatar";
        QByteArray avatarBytes;
        in >> avatarBytes;

        const qint64 version = _userService->setAvatar(sessionUserId, avatarBytes);
        if (version == 0)
            return ResponseBuilder::error(MessageType::User, "Failed");

        return ResponseBuilder::success(MessageType::User, Action::AvatarUpdated, version);
    }

    case Action::GetProfileAvatar: {
        qDebug() << "GetProfileAvatar";

        QByteArray bytes = _userService->getAvatar(sessionUserId);
        if (!bytes.isEmpty())
            return ResponseBuilder::success(MessageType::User,
                                            Action::AvatarData,
                                            sessionUserId,
                                            _userService->getAvatarVersion(sessionUserId),
                                            bytes);
        return {};
    }
    case Action::GetUserAvatar: {
        int userId;
        in >> userId;
        qDebug() << "GetUserAvatar" << userId;

        QByteArray bytes = _userService->getAvatar(userId);
        if (!bytes.isEmpty())
            return ResponseBuilder::success(MessageType::User,
                                            Action::AvatarData,
                                            userId,
                                            _userService->getAvatarVersion(userId),
                                            bytes);
        return {};
    }
    case Action::UpdateProfile: {
        QString birthday, about;
        in >> birthday >> about;

        if (!_userService->updateProfile(sessionUserId, birthday, about))
            return ResponseBuilder::error(MessageType::User, "Invalid profile data");

        return ResponseBuilder::success(MessageType::User,
                                        Action::ProfileUpdated,
                                        _userService->getProfile(sessionUserId));
    }

    case Action::GetProfile: {
        int targetId;
        in >> targetId;

        const Profile profile = _userService->getProfile(targetId);
        if (profile.userId >= 0)
            return ResponseBuilder::success(MessageType::User, Action::ProfileLoaded, profile);
        return {};
    }
    case Action::GetPresence: {
        QList<int> ids;
        in >> ids;

        const QSet<int> unique(ids.begin(), ids.end());
        if (unique.isEmpty() || unique.size() > 200)
            return ResponseBuilder::error(MessageType::User, "Invalid ids count");

        HandlerResult result;
        result.presenceRequest = unique.values();
        return result;
    }
    default:
        return ResponseBuilder::error(MessageType::User, "Unknown action");
    }
}
