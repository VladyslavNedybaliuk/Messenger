#pragma once

#include <QByteArray>
#include <QString>
#include <QUrl>

class AvatarStorage
{
public:
    explicit AvatarStorage(const QString &rootDir);

    QString userPath(int userId, qint64 version = 0) const;
    QString chatPath(int chatId, qint64 version = 0) const;

    bool exists(const QString &path) const;
    bool save(const QString &path, const QByteArray &bytes) const;
    QByteArray read(const QString &path) const;

    void removeOldUser(int userId, const QString &keepPath) const;
    void removeOldChat(int chatId, const QString &keepPath) const;
    void clear() const;

    QUrl avatarUrlForChat(int chatId, qint64 version = 0) const;
    QUrl avatarUrlForUser(int userId, qint64 version = 0) const;

private:
    static QString chatPrefix(int chatId);
    static QString suffix(qint64 version);
    static QString userFileName(int userId, qint64 version);

    void removeOld(const QString &prefix, const QString &keepPath) const;

    QString _root;
};
