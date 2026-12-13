
#include "SessionViewModel.hpp"

SessionViewModel::SessionViewModel(SessionModel *sessionModel,
                                   SessionService *sessionService,
                                   QObject *parent)
    : QObject(parent)
    , _sessionModel(sessionModel)
    , _sessionService(sessionService)
{
    connect(_sessionModel, &SessionModel::userInfoChanged, this, &SessionViewModel::userInfoChanged);
}

void SessionViewModel::setAvatar(const QUrl &fileUrl)
{
    _sessionService->setAvatar(fileUrl);
}

void SessionViewModel::updateProfile(const QString &birthday, const QString &about)
{
    _sessionService->updateProfile(birthday, about);
}

void SessionViewModel::logout()
{
    _sessionService->logout();
    _sessionModel->clearSession();
}
