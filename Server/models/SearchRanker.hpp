#pragma once

#include <QString>
#include <QStringList>

namespace SearchRanker {

inline int score(const QString &query, const QString &name, const QString &login = {})
{
    const QString n = name.toCaseFolded();
    const QString l = login.toCaseFolded();

    if (!l.isEmpty()) {
        if (l == query)
            return 100;
        if (l.startsWith(query))
            return 80;
    }
    if (n == query)
        return 90;
    if (n.startsWith(query))
        return 70;

    for (const QString &w : n.split(' ', Qt::SkipEmptyParts))
        if (w.startsWith(query))
            return 60;

    if (n.contains(query))
        return 30;
    if (!l.isEmpty() && l.contains(query))
        return 20;
    return 0;
}

}
