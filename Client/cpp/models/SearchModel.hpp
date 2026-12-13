#pragma once

#include "../database/UserTable.hpp"
#include "../models/UserModel.hpp"
#include "AvatarStorage.hpp"
#include "SearchItem.hpp"

#include <QAbstractListModel>
#include <QSet>

class SearchModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Roles {
        IsChatRole = Qt::UserRole + 1,
        IdRole,
        NameRole,
        SubtitleRole,
        LoginRole,
        AvatarUrlRole,
    };

    explicit SearchModel(UserTable *userTable,
                         UserModel *userModel,
                         AvatarStorage *avatarStorage,
                         QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setResults(const QList<SearchItem> &items);
    void clear();

    QList<SearchItem> items() const { return _items; }
    std::optional<User> userById(int userId) const;
    std::optional<Chat> chatById(int chatId) const;

    void setUserAvatarReady(int userId, qint64 version);
    void setChatAvatarReady(int chatId);

signals:
    void requestChatAvatar(int chatId);
    void requestUserAvatar(int userId);

private:
    UserTable *_userTable;
    UserModel *_userModel;
    AvatarStorage *_avatarStorage;

    QVariant userData(const User &u, int role) const;
    QVariant chatData(const Chat &c, int role) const;

    QList<SearchItem> _items;
};
