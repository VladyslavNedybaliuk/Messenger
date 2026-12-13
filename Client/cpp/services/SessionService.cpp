#include "SessionService.hpp"

#include "AvatarEncoder.hpp"

#include <QDebug>

SessionService::SessionService(Client *client, SessionModel *sessionModel, QObject *parent)
    : QObject(parent)
    , _client(client)
    , _sessionModel(sessionModel)
{
    connect(_sessionModel, &SessionModel::requestAvatar, this, &SessionService::onRequestAvatar);
    connect(_sessionModel, &SessionModel::avatarUploaded, this, &SessionService::onAvatarUploaded);
    connect(_sessionModel, &SessionModel::requestProfile, this, &SessionService::onRequestProfile);
}

void SessionService::onRequestAvatar()
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::GetProfileAvatar;
    _client->sendMessage(MessageType::User, payload);
}

void SessionService::onAvatarUploaded(quint64 version)
{
    if (_pendingAvatar.isEmpty())
        return;

    _sessionModel->saveAvatar(_pendingAvatar, version);
    _pendingAvatar.clear();
}

void SessionService::setAvatar(const QUrl &fileUrl)
{
    QString error;
    const QByteArray bytes = AvatarEncoder::encode(fileUrl, &error);
    if (bytes.isEmpty()) {
        qWarning() << error;
        emit errorOccurred(error);
        return;
    }

    _pendingAvatar = bytes;
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::SetProfileAvatar << bytes;
    _client->sendMessage(MessageType::User, payload);
}

void SessionService::logout()
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::Logout;
    _client->sendMessage(MessageType::Auth, payload);
}

void SessionService::updateProfile(const QString &birthday, const QString &about)
{
    const QString trimmedAbout = about.trimmed();

    if (trimmedAbout.size() > 200) {
        emit errorOccurred(tr("About is too long (max 200 characters)."));
        return;
    }

    if (!birthday.isEmpty()) {
        const QDate d = QDate::fromString(birthday, Qt::ISODate);
        if (!d.isValid() || d > QDate::currentDate()) {
            emit errorOccurred(tr("Invalid birthday."));
            return;
        }
    }

    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::UpdateProfile << birthday << trimmedAbout;
    _client->sendMessage(MessageType::User, payload);
}

void SessionService::onRequestProfile()
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::GetProfile << _sessionModel->user().id;
    _client->sendMessage(MessageType::User, payload);
}
