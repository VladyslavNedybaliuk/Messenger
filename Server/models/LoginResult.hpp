#pragma once

#include <QString>

struct LoginResult
{
    int userId = -1;
    QString token;
    QString name;

    LoginResult() = default;
    LoginResult(int id)
        : userId(id)
    {}
    LoginResult(int id, QString token)
        : userId(id)
        , token(std::move(token))
    {}
};
