#include "AuthViewModel.hpp"

AuthViewModel::AuthViewModel(AuthService *authService, QObject *parent)
    : QObject(parent)
    , _authService(authService)
{}

void AuthViewModel::sendAuth(const QString &login, const QString &password)
{
    _authService->loginbyPassword(login, password);
}

void AuthViewModel::sendRegister(const QString &name, const QString &login, const QString &password)
{
    _authService->registerUser(name, login, password);
}

void AuthViewModel::resetPassword(const QString &login, const QString &code, const QString &newPassword)
{
    _authService->resetPassword(login.trimmed(), code, newPassword);
}
