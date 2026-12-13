#pragma once

#include "../services/AuthService.hpp"

#include <QObject>

class AuthViewModel : public QObject
{
    Q_OBJECT

public:
    AuthViewModel(AuthService *authService, QObject *parent = nullptr);

    Q_INVOKABLE void sendAuth(const QString &login, const QString &password);
    Q_INVOKABLE void resetPassword(const QString &login,
                                   const QString &code,
                                   const QString &newPassword);
    Q_INVOKABLE void sendRegister(const QString &name,
                                  const QString &login,
                                  const QString &password);
private:
    AuthService *_authService;
};
