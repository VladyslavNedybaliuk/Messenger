#pragma once

#include "AvatarStorage.hpp"
#include "User.hpp"

#include <QObject>
#include <QSettings>
#include <QString>
#include <QUrl>

class SessionModel : public QObject
{
    Q_OBJECT
signals:
    void loginSuccess();
    void loginFailed();
    void loggedOut();
    void userInfoChanged();
    void avatarUploaded(quint64 version);
    void requestAvatar();
    void requestProfile();

public:
    explicit SessionModel(AvatarStorage *avatarStorage, QObject *parent = nullptr);

    void setToken(const QString &token);
    void setUser(const User &user);
    void clearSession();
    bool isAuthorized() const;
    void setProfile(const QString &birthday, const QString &about);

public:
    User user() const { return _user; };
    QString token() const { return _token; };
    void setAvatar(const QString &path, quint64 version);
    void saveAvatar(const QByteArray bytes, quint64 version);

    QVariantMap profile() const;

private:
    void saveToStorage();
    void loadFromStorage();
    QUrl avatarUrl() const;

private:
    User _user;
    AvatarStorage *_avatarStorage;
    QString _token;
    QUrl _avatarUrl;
    QString _birthday;
    QString _about;
    bool _isAuthorized = false;
};
