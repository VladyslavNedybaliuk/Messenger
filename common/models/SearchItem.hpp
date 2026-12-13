#pragma once

#include <QDataStream>

#include "Chat.hpp"
#include "User.hpp"

struct SearchItem
{
    enum Kind : quint8 { UserKind, ChatKind };

    Kind kind = UserKind;
    User user;
    Chat chat;
};

inline QDataStream &operator<<(QDataStream &out, const SearchItem &it)
{
    out << static_cast<quint8>(it.kind);
    if (it.kind == SearchItem::UserKind)
        out << it.user;
    else
        out << it.chat;
    return out;
}

inline QDataStream &operator>>(QDataStream &in, SearchItem &it)
{
    quint8 k = 0;
    in >> k;
    it.kind = static_cast<SearchItem::Kind>(k);
    if (it.kind == SearchItem::UserKind)
        in >> it.user;
    else
        in >> it.chat;
    return in;
}
