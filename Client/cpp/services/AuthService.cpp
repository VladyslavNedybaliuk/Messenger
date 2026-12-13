#include "AuthService.hpp"

AuthService::AuthService(Client *client, SessionModel *session, QObject *parent)
    : QObject(parent)
    , _client(client)
    , _session(session)
{
    connect(client, &Client::connected, this, &AuthService::tryAutoLogin);
}

void AuthService::tryAutoLogin()
{
    if (!_session->isAuthorized())
        return;
    loginByToken(_session->token());
}

void AuthService::registerUser(const QString &name, const QString &login, const QString &password)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << name << login << password;

    _client->sendMessage(MessageType::Register, payload);
}

void AuthService::loginbyPassword(const QString &login, const QString &password)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::LoginByPassword << login << password;

    _client->sendMessage(MessageType::Auth, payload);
}

void AuthService::loginByToken(const QString &token)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::LoginByToken << token;

    _client->sendMessage(MessageType::Auth, payload);
}

void AuthService::resetPassword(const QString &login, const QString &code, const QString &newPassword)
{
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out << Action::ResetPassword << login << code << newPassword;

    _client->sendMessage(MessageType::Auth, payload);
}
