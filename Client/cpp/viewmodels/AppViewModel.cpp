#include "AppViewModel.hpp"

AppViewModel::AppViewModel(SessionModel *sessionModel,
                           AuthService *authService,
                           AuthViewModel *authViewModel,
                           QObject *parent)
    : QObject(parent)
    , _sessionModel(sessionModel)
    , _authService(authService)
    , _authViewModel(authViewModel)
    , _contextModel(std::make_unique<ContextModel>(this))
{
    connect(_contextModel.get(),
            &ContextModel::currentPageChanged,
            this,
            &AppViewModel::currentPageChanged);
    connect(_sessionModel, &SessionModel::loginSuccess, this, &AppViewModel::onLoginSuccess);
    connect(_sessionModel, &SessionModel::loginFailed, this, &AppViewModel::onLoginFailed);
    connect(_sessionModel, &SessionModel::loggedOut, this, &AppViewModel::start);

    start();
}

void AppViewModel::start()
{
    if (_sessionModel->isAuthorized()) {
        _contextModel->setCurrentPage(ContextModel::LOGIN_PAGE);
        return;
    }
    _contextModel->setCurrentPage(ContextModel::LOGIN_PAGE);
}

void AppViewModel::onLoginSuccess()
{
    _contextModel->setCurrentPage(ContextModel::CHATS_PAGE);
}

void AppViewModel::onLoginFailed()
{
    _contextModel->setCurrentPage(ContextModel::LOGIN_PAGE);
}

QUrl AppViewModel::currentPagePath() const
{
    return _contextModel->currentPagePath();
}

ContextModel::PageEnum AppViewModel::currentPage() const noexcept
{
    return _contextModel->currentPage();
}

void AppViewModel::setCurrentPage(ContextModel::PageEnum page)
{
    _contextModel->setCurrentPage(page);
}

void AppViewModel::openPreviousPage()
{
    _contextModel->openPreviousPage();
}
