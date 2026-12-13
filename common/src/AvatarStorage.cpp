#include "AvatarStorage.hpp"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QStringList>

AvatarStorage::AvatarStorage(const QString &rootDir)
    : _root(rootDir)
{}

QString AvatarStorage::userPath(int userId, qint64 version) const
{
    return _root + "/" + userFileName(userId, version);
}

QString AvatarStorage::chatPath(int chatId, qint64 version) const
{
    return _root + "/" + chatPrefix(chatId) + suffix(version);
}

bool AvatarStorage::exists(const QString &path) const
{
    return QFile::exists(path);
}

bool AvatarStorage::save(const QString &path, const QByteArray &bytes) const
{
    if (!QDir().mkpath(_root))
        return false;
    QSaveFile file(path);
    return file.open(QIODevice::WriteOnly) && file.write(bytes) == bytes.size() && file.commit();
}

QByteArray AvatarStorage::read(const QString &path) const
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
}

void AvatarStorage::removeOldUser(int userId, const QString &keepPath) const
{
    removeOld(QString::number(userId), keepPath);
}

void AvatarStorage::removeOldChat(int chatId, const QString &keepPath) const
{
    removeOld(chatPrefix(chatId), keepPath);
}

QUrl AvatarStorage::avatarUrlForChat(int chatId, qint64 version) const
{
    const QString path = chatPath(chatId, version);
    return exists(path) ? QUrl::fromLocalFile(path) : QUrl();
}

QUrl AvatarStorage::avatarUrlForUser(int userId, qint64 version) const
{
    const QString path = userPath(userId, version);
    return exists(path) ? QUrl::fromLocalFile(path) : QUrl();
}

QString AvatarStorage::chatPrefix(int chatId)
{
    return "chat_" + QString::number(chatId);
}

QString AvatarStorage::suffix(qint64 version)
{
    return (version > 0 ? "_" + QString::number(version) : QString()) + ".jpg";
}

QString AvatarStorage::userFileName(int userId, qint64 version)
{
    return QString::number(userId) + suffix(version);
}

void AvatarStorage::removeOld(const QString &prefix, const QString &keepPath) const
{
    const QString keepName = QFileInfo(keepPath).fileName();
    const QStringList files = QDir(_root).entryList({prefix + "_*.jpg"}, QDir::Files);
    for (const QString &name : files)
        if (name != keepName)
            QFile::remove(_root + "/" + name);
}

void AvatarStorage::clear() const
{
    const QDir dir(_root);
    const QStringList files = dir.entryList({"*.jpg"}, QDir::Files);
    for (const QString &name : files)
        QFile::remove(dir.filePath(name));
}
