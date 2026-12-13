#pragma once

#include "../models/SessionModel.hpp"
#include "../services/SessionService.hpp"

#include <QObject>

class SessionViewModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantMap profile READ profile NOTIFY userInfoChanged)

public:
    explicit SessionViewModel(SessionModel *sessionModel,
                              SessionService *sessionService,
                              QObject *parent = nullptr);

    Q_INVOKABLE void setAvatar(const QUrl &fileUrl);
    Q_INVOKABLE void updateProfile(const QString &birthday, const QString &about);
    Q_INVOKABLE void logout();

    QVariantMap profile() const { return _sessionModel->profile(); }

signals:
    void userInfoChanged();

private:
    SessionModel *_sessionModel;
    SessionService *_sessionService;
};
