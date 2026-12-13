#include "SessionModel.hpp"

SessionModel::SessionModel(AvatarStorage *avatarStorage, QObject *parent)
    : QObject(parent)
    , _avatarStorage(avatarStorage)
{
    loadFromStorage();
}

void SessionModel::setToken(const QString &token)
{
    _token = token;
    _isAuthorized = !_token.isEmpty();
    saveToStorage();
}

QVariantMap SessionModel::profile() const
{
    return {
        {"id", _user.id},
        {"login", _user.login},
        {"name", _user.name},
        {"avatarUrl", avatarUrl()},
        {"birthday", _birthday},
        {"about", _about},
    };
}

void SessionModel::setUser(const User &user)
{
    _user = user;
    _avatarUrl.clear();

    if (user.avatarVersion > 0) {
        const QString path = _avatarStorage->userPath(user.id, user.avatarVersion);
        if (_avatarStorage->exists(path))
            _avatarUrl = QUrl::fromLocalFile(path);
        else
            emit requestAvatar();
    }

    emit requestProfile();
    emit userInfoChanged();
}

void SessionModel::setAvatar(const QString &path, quint64 version)
{
    _user.avatarVersion = version;
    _avatarUrl = QUrl::fromLocalFile(path);

    emit userInfoChanged();
}

void SessionModel::saveAvatar(const QByteArray bytes, quint64 version)
{
    const QString path = _avatarStorage->userPath(_user.id, version);
    if (!_avatarStorage->save(path, bytes)) {
        qWarning() << "failed to save avatar" << path;
        return;
    }
    _avatarStorage->removeOldUser(_user.id, path);

    setAvatar(path, version);
}

QUrl SessionModel::avatarUrl() const
{
    if (_avatarUrl.isEmpty())
        return {};

    return _avatarUrl;
}

void SessionModel::clearSession()
{
    _token.clear();
    _isAuthorized = false;
    _user = {};
    _birthday.clear();
    _about.clear();
    saveToStorage();
    emit loggedOut();
    _avatarStorage->clear();
}

bool SessionModel::isAuthorized() const
{
    return !_token.isEmpty();
}

void SessionModel::saveToStorage()
{
    QSettings settings("HoneyMessenger", "MessengerClient");
    settings.setValue("auth/token", _token);
}

void SessionModel::loadFromStorage()
{
    QSettings settings("HoneyMessenger", "MessengerClient");
    _token = settings.value("auth/token", "").toString();
}

void SessionModel::setProfile(const QString &birthday, const QString &about)
{
    if (_birthday == birthday && _about == about)
        return;

    _birthday = birthday;
    _about = about;
    emit userInfoChanged();
}
