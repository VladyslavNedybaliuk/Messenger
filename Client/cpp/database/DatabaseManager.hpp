#pragma once

#include <QSqlDatabase>
#include <QString>

class DatabaseManager
{
public:
    DatabaseManager(const QString &path);
    QSqlDatabase &getDatabase();

    void clearAll();

private:
    QSqlDatabase db;

    bool initTables();
};
