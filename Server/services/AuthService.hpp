#pragma once

#include "../database/UserTable.hpp"
#include "../models/LoginResult.hpp"

class AuthService
{
public:
    enum HashAlgo { LegacySha256 = 0, Pbkdf2Sha256 = 1 };

    static constexpr int kPbkdf2Iterations = 50000;
    static constexpr int kSaltSize = 16;
    static constexpr int kKeySize = 32;

    explicit AuthService(UserTable *repo);

    LoginResult registerUser(const QString &name, const QString &login, const QString &password);
    LoginResult loginByPassword(const QString &login, const QString &password);
    LoginResult loginByToken(const QString &token);
    LoginResult resetPassword(const QString &login, const QString &code, const QString &newPassword);

private:
    UserTable *_repo;
    QString _resetCode;
    QString generateToken();

    static QByteArray randomSalt();
    static QByteArray derivePbkdf2(const QString &password, const QByteArray &salt);
    static QByteArray legacySha256(const QString &password);
    static bool constantTimeEquals(const QByteArray &a, const QByteArray &b);
};
