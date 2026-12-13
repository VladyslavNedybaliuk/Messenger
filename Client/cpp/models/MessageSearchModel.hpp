#pragma once

#include "../models/ChatModel.hpp"
#include "Message.hpp"
#include "SessionModel.hpp"

#include <QAbstractListModel>
#include <QList>
#include <QString>

class MessageSearchModel : public QAbstractListModel
{
    Q_OBJECT

    Q_PROPERTY(int count READ count NOTIFY countChanged)
    Q_PROPERTY(QString query READ query NOTIFY queryChanged)

public:
    enum Roles {
        MessageIdRole = Qt::UserRole + 1,
        ChatIdRole,
        ChatNameRole,
        SenderRole,
        ContentRole,
        TimeRole,
        SnippetRole,
        AvatarUrlRole,
        IsOwnRole
    };

    explicit MessageSearchModel(ChatModel *chatModel,
                                SessionModel *sessionModel,
                                QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    int count() const { return _items.size(); }
    QString query() const { return _query; }

    static QString snippet(const QString &content, const QString &query);
    static constexpr QChar kMarkStart = QChar(0x0001);
    static constexpr QChar kMarkEnd = QChar(0x0002);

    void expect(const QString &query);
    void setResults(const QString &query, const QList<Message> &items);
    void clear();

signals:
    void countChanged();
    void queryChanged();

private:
    ChatModel *_chatModel;
    SessionModel *_sessionModel;
    QList<Message> _items;
    QString _query;
};
