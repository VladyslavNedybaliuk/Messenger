#include "AuthHandler.hpp"
#include "MessageTypes.hpp"
#include "User.hpp"

#include <QDebug>

AuthHandler::AuthHandler(ErrorViewModel *errorViewModel, SessionModel *sessionModel)
    : IHandler(errorViewModel)
    , _sessionModel(sessionModel)
{}

void AuthHandler::handle(const QByteArray &payload)
{
    QDataStream in(payload);
    quint8 rawAction;
    in >> rawAction;

    Action action = static_cast<Action>(rawAction);
    switch (action) {
    case Action::Success: {
        QString token;
        User user;
        in >> token >> user;

        _sessionModel->setUser(user);
        _sessionModel->setToken(token);
        _sessionModel->loginSuccess();

        break;
    }
    case Action::Error: {
        QString errorMessage;
        in >> errorMessage;

        _sessionModel->clearSession();
        _sessionModel->loginFailed();
        _errorService->report(errorMessage);

        break;
    }
    default:
        break;
    }
}
