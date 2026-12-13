#pragma once

#include <QList>
#include <QObject>
#include <QStack>
#include <QUrl>

class ContextModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QUrl currentPagePath READ currentPagePath NOTIFY currentPageChanged FINAL)
    Q_PROPERTY(
        PageEnum currentPage READ currentPage WRITE setCurrentPage NOTIFY currentPageChanged FINAL)
public:
    enum PageEnum {
        LOADING_PAGE = 1,
        LOGIN_PAGE,
        REGISTER_PAGE,
        FORGOT_PASSWORD_PAGE,
        HOME_PAGE,
        CHATS_PAGE,
        CHAT_PAGE,
        SETTINGS_PAGE,
        PROFILE_PAGE,
        EDIT_PROFILE_PAGE,
        SEARCH_PAGE
    };
    Q_ENUM(PageEnum)

    struct PageDTO
    {
        QUrl url;
        PageEnum page;
        qint8 level;
    };

    explicit ContextModel(QObject *parent = nullptr);

    QUrl currentPagePath() const;
    PageEnum currentPage() const noexcept;
    void setCurrentPage(PageEnum val) noexcept;

    void openPreviousPage();

signals:
    void currentPageChanged();

private:
    static QList<PageDTO> _pages;
    QStack<PageDTO *> _pageStack;
};
