#include "ContextModel.hpp"

#include <QDebug>
#include <algorithm>

QList<ContextModel::PageDTO> ContextModel::_pages = {
    {QUrl{"qrc:/qt/qml/Client/qml/pages/AuthPages/LoginPage/LoadingPage.qml"},
     PageEnum::LOADING_PAGE,
     1},
    {QUrl{"qrc:/qt/qml/Client/qml/pages/AuthPages/LoginPage/LoginPage.qml"},
     PageEnum::LOGIN_PAGE,
     1},
    {QUrl{"qrc:/qt/qml/Client/qml/pages/AuthPages/RegisterPage/RegisterPage.qml"},
     PageEnum::REGISTER_PAGE,
     2},
    {QUrl{"qrc:/qt/qml/Client/qml/pages/AuthPages/ForgotPasswordPage/ForgotPasswordPage.qml"},
     PageEnum::FORGOT_PASSWORD_PAGE,
     2},
    {QUrl{"qrc:/qt/qml/Client/qml/pages/HomePage/HomePage.qml"}, PageEnum::HOME_PAGE, 1},
    {QUrl{"qrc:/qt/qml/Client/qml/pages/ChatsPage/ChatsPage.qml"}, PageEnum::CHATS_PAGE, 1},
    {QUrl{"qrc:/qt/qml/Client/qml/pages/ChatsPage/ChatPage/ChatPage.qml"},
     PageEnum::CHAT_PAGE,
     3},
    {QUrl{"qrc:/qt/qml/Client/qml/pages/ChatsPage/SearchPage.qml"}, PageEnum::SEARCH_PAGE, 2},
    {QUrl{"qrc:/qt/qml/Client/qml/pages/HomePage/SettingsPage.qml"}, PageEnum::SETTINGS_PAGE, 1},
    {QUrl{"qrc:/qt/qml/Client/qml/pages/ProfilePage/ProfilePage.qml"},
     PageEnum::PROFILE_PAGE,
     1},
    {QUrl{"qrc:/qt/qml/Client/qml/pages/ProfilePage/EditProfilePage.qml"},
     PageEnum::EDIT_PROFILE_PAGE,
     2}};

ContextModel::ContextModel(QObject *parent)
    : QObject(parent)
{}

QUrl ContextModel::currentPagePath() const
{
    PageDTO *currentPage = _pageStack.top();
    return currentPage->url;
}

ContextModel::PageEnum ContextModel::currentPage() const noexcept
{
    PageDTO *currentPage = _pageStack.top();
    return currentPage->page;
}

void ContextModel::setCurrentPage(PageEnum val) noexcept
{
    auto newPage = std::find_if(_pages.begin(), _pages.end(), [&val](const PageDTO &item) {
        return item.page == val;
    });

    if (_pageStack.empty()) {
        _pageStack.push(&(*newPage));
        emit currentPageChanged();

        return;
    }

    PageDTO *currentPage = _pageStack.top();

    if (currentPage->page != val) {
        while (!_pageStack.empty() && newPage->level <= currentPage->level) {
            _pageStack.pop();
        }
        _pageStack.push(&(*newPage));

        emit currentPageChanged();
    }
}

void ContextModel::openPreviousPage()
{
    if (!_pageStack.empty() && _pageStack.size() > 1) {
        _pageStack.pop();

        emit currentPageChanged();
    }
}
