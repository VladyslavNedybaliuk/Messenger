#include "AuthHandler.hpp"
#include "../models/LoginResult.hpp"
#include "ResponseBuilder.hpp"

#include <QDebug>

AuthHandler::AuthHandler(AuthService *authService, UserService *userService)
    : _authService(authService)
    , _userService(userService)
{}

HandlerResult AuthHandler::handle(const QByteArray &payload, int userId)
{
    QDataStream in(payload);

    quint8 rawAction;
    in >> rawAction;

    Action action = static_cast<Action>(rawAction);

    switch (action) {
    case Action::LoginByPassword: {
        QString login, password;
        in >> login >> password;
        qDebug() << "LoginByPassword" << login;

        LoginResult loginResult = _authService->loginByPassword(login, password);
        if (loginResult.token.isEmpty())
            return ResponseBuilder::error(MessageType::Auth, "Wrong login or password");

        User user = _userService->getById(loginResult.userId);

        HandlerResult result = ResponseBuilder::success(MessageType::Auth,
                                                        Action::Success,
                                                        loginResult.token,
                                                        user);
        result.authenticatedUserId = loginResult.userId;
        return result;
    }
    case Action::Logout: {
        HandlerResult result;
        result.loggedOut = userId >= 0;
        return result;
    }
    case Action::ResetPassword: {
        QString login, code, newPassword;
        in >> login >> code >> newPassword;
        qDebug() << "ResetPassword" << login;

        const LoginResult resetResult = _authService->resetPassword(login, code, newPassword);
        if (resetResult.token.isEmpty())
            return ResponseBuilder::error(MessageType::Auth,
                                          "Wrong login or recovery code, or the new password is too short");

        const User user = _userService->getById(resetResult.userId);
        HandlerResult result = ResponseBuilder::success(MessageType::Auth,
                                                        Action::Success,
                                                        resetResult.token,
                                                        user);
        result.authenticatedUserId = resetResult.userId;
        return result;
    }
    case Action::LoginByToken: {
        qDebug() << "LoginByToken";

        QString token;
        in >> token;

        LoginResult loginResult = _authService->loginByToken(token);
        User user = _userService->getById(loginResult.userId);

        if (loginResult.userId == -1)
            return ResponseBuilder::error(MessageType::Auth, "invalid token");

        HandlerResult result = ResponseBuilder::success(MessageType::Auth,
                                                        Action::Success,
                                                        loginResult.token,
                                                        user);
        result.authenticatedUserId = loginResult.userId;
        return result;
    }
    default:
        return ResponseBuilder::error(MessageType::Message, "Unknown action");
    }
}
