#pragma once

#include "../network/Client.hpp"

#include <QObject>
#include <QUrl>

class SessionService : public QObject
{
    Q_OBJECT

public:
    explicit SessionService(Client *client, SessionModel *sessionModel, QObject *parent = nullptr);

    void setAvatar(const QUrl &fileUrl);
    void updateProfile(const QString &birthday, const QString &about);
    void logout();

signals:
    void errorOccurred(const QString &message);

private slots:
    void onRequestAvatar();
    void onAvatarUploaded(quint64 version);
    void onRequestProfile();

private:
    Client *_client;
    SessionModel *_sessionModel;
    QByteArray _pendingAvatar;
};
