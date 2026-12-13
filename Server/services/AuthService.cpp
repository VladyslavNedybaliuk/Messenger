#include "AuthService.hpp"

#include <QCryptographicHash>
#include <QDebug>
#include <QPasswordDigestor>
#include <QRandomGenerator>
#include <QUuid>

AuthService::AuthService(UserTable *repo)
    : _repo(repo)
    , _resetCode(qEnvironmentVariable("MESSENGER_RESET_CODE", "admin"))
{
    if (_resetCode.isEmpty())
        qInfo() << "Password recovery is disabled (MESSENGER_RESET_CODE is empty)";
    else if (_resetCode == "admin")
        qWarning() << "Password recovery uses the default code; set MESSENGER_RESET_CODE";
}

QByteArray AuthService::randomSalt()
{
    QByteArray salt(kSaltSize, Qt::Uninitialized);
    for (int i = 0; i < kSaltSize; ++i)
        salt[i] = static_cast<char>(QRandomGenerator::system()->bounded(256));
    return salt;
}

QByteArray AuthService::derivePbkdf2(const QString &password, const QByteArray &salt)
{
    return QPasswordDigestor::deriveKeyPbkdf2(QCryptographicHash::Sha256,
                                              password.toUtf8(),
                                              salt,
                                              kPbkdf2Iterations,
                                              kKeySize);
}

QByteArray AuthService::legacySha256(const QString &password)
{
    return QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256);
}

bool AuthService::constantTimeEquals(const QByteArray &a, const QByteArray &b)
{
    if (a.size() != b.size())
        return false;
    unsigned char diff = 0;
    for (qsizetype i = 0; i < a.size(); ++i)
        diff |= static_cast<unsigned char>(a[i]) ^ static_cast<unsigned char>(b[i]);
    return diff == 0;
}

LoginResult AuthService::registerUser(const QString &name,
                                      const QString &login,
                                      const QString &password)
{
    const QString trimmedLogin = login.trimmed();
    const QString trimmedName = name.trimmed();

    if (trimmedLogin.size() < 3 || trimmedLogin.size() > 32 || trimmedName.isEmpty()
        || trimmedName.size() > 64 || password.size() < 6 || password.size() > 128) {
        qDebug() << "registerUser: invalid input";
        return {};
    }
    if (_repo->exists(trimmedLogin)) {
        qDebug() << "registerUser: login already exists";
        return {};
    }

    const QByteArray salt = randomSalt();
    const QByteArray hash = derivePbkdf2(password, salt);
    if (!_repo->create(trimmedLogin, hash, salt, Pbkdf2Sha256, trimmedName)) {
        qDebug() << "registerUser: create error";
        return {};
    }

    const User user = _repo->findByLogin(trimmedLogin);
    if (user.id == -1)
        return {};

    const QString token = generateToken();
    if (!_repo->saveToken(user.id, token))
        return {};

    return {user.id, token};
}

LoginResult AuthService::loginByPassword(const QString &login, const QString &password)
{
    const User user = _repo->findByLogin(login.trimmed());
    if (user.id == -1)
        return {};

    bool ok = false;
    if (user.hashAlgo == Pbkdf2Sha256 && !user.salt.isEmpty()) {
        ok = constantTimeEquals(user.passwordHash, derivePbkdf2(password, user.salt));
    } else {
        ok = constantTimeEquals(user.passwordHash, legacySha256(password));
        if (ok) {
            const QByteArray salt = randomSalt();
            if (_repo->updatePassword(user.id, derivePbkdf2(password, salt), salt, Pbkdf2Sha256))
                qInfo() << "Password hash upgraded to PBKDF2 for user" << user.id;
        }
    }
    if (!ok)
        return {};

    const QString token = generateToken();
    if (!_repo->saveToken(user.id, token))
        return {};

    return {user.id, token};
}

LoginResult AuthService::resetPassword(const QString &login,
                                       const QString &code,
                                       const QString &newPassword)
{
    if (_resetCode.isEmpty() || newPassword.size() < 6 || newPassword.size() > 128)
        return {};
    if (!constantTimeEquals(code.toUtf8(), _resetCode.toUtf8()))
        return {};

    const User user = _repo->findByLogin(login.trimmed());
    if (user.id == -1)
        return {};

    const QByteArray salt = randomSalt();
    if (!_repo->updatePassword(user.id, derivePbkdf2(newPassword, salt), salt, Pbkdf2Sha256))
        return {};

    const QString token = generateToken();
    if (!_repo->saveToken(user.id, token))
        return {};

    qInfo() << "Password reset for user" << user.id;
    return {user.id, token};
}

LoginResult AuthService::loginByToken(const QString &token)
{
    if (token.isEmpty())
        return {};

    const User user = _repo->findByToken(token);
    if (user.id == -1) {
        qDebug() << "loginByToken: invalid token";
        return {};
    }

    return {user.id, token};
}

QString AuthService::generateToken()
{
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}
