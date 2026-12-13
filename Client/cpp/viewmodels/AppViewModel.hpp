#pragma once

#include "../models/ContextModel.hpp"
#include "../models/SessionModel.hpp"
#include "../services/AuthService.hpp"
#include "../viewmodels/AuthViewModel.hpp"

#include <QObject>

class AppViewModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QUrl currentPagePath READ currentPagePath NOTIFY currentPageChanged FINAL)
    Q_PROPERTY(ContextModel::PageEnum currentPage READ currentPage WRITE setCurrentPage NOTIFY
                   currentPageChanged FINAL)

public:
    explicit AppViewModel(SessionModel *sessionService,
                          AuthService *authService,
                          AuthViewModel *authViewModel,
                          QObject *parent = nullptr);

    QUrl currentPagePath() const;
    ContextModel::PageEnum currentPage() const noexcept;

    Q_INVOKABLE void setCurrentPage(ContextModel::PageEnum page);
    Q_INVOKABLE void openPreviousPage();

signals:
    void currentPageChanged();

private slots:
    void onLoginSuccess();
    void onLoginFailed();

private:
    void start();

    SessionModel *_sessionModel;
    AuthService *_authService;
    AuthViewModel *_authViewModel;
    std::unique_ptr<ContextModel> _contextModel;
};
