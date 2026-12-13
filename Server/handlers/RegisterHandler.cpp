#include <QDebug>

#include "RegisterHandler.hpp"
#include "ResponseBuilder.hpp"

RegisterHandler::RegisterHandler(AuthService *authService)
    : _authService(authService)
{}

HandlerResult RegisterHandler::handle(const QByteArray &payload, int userId)
{
    QDataStream in(payload);

    QString name, login, password;
    in >> name >> login >> password;

    qDebug() << "Register:" << login;

    if (name.trimmed().isEmpty() || name.trimmed().size() > 64)
        return ResponseBuilder::error(MessageType::Auth, "Name must be 1-64 characters");
    if (login.trimmed().size() < 3 || login.trimmed().size() > 32)
        return ResponseBuilder::error(MessageType::Auth, "Login must be 3-32 characters");
    if (password.size() < 6 || password.size() > 128)
        return ResponseBuilder::error(MessageType::Auth, "Password must be 6-128 characters");

    LoginResult loginResult = _authService->registerUser(name, login, password);

    if (loginResult.token.isEmpty())
        return ResponseBuilder::error(MessageType::Auth, "Invalid data or user already exists");

    User user(loginResult.userId, login, name);

    HandlerResult result = ResponseBuilder::success(MessageType::Auth,
                                                    Action::Success,
                                                    loginResult.token,
                                                    user);
    result.authenticatedUserId = loginResult.userId;
    return result;
}
