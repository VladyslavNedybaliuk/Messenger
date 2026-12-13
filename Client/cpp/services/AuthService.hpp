#pragma once

#include "../models/SessionModel.hpp"
#include "../network/Client.hpp"

#include <QString>

class AuthService : public QObject
{
    Q_OBJECT
signals:
    void loginSuccess();
    void loginFailed();

public:
    AuthService(Client *client, SessionModel *session, QObject *parent = nullptr);

    void tryAutoLogin();
    void registerUser(const QString &name, const QString &login, const QString &password);
    void loginbyPassword(const QString &login, const QString &password);
    void loginByToken(const QString &token);
    void resetPassword(const QString &login, const QString &code, const QString &newPassword);

private:
    QString _token;
    Client *_client;
    SessionModel *_session;
};
