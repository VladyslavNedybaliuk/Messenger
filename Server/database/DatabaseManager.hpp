#pragma once

#include <QSqlDatabase>
#include <QString>

class DatabaseManager
{
public:
    DatabaseManager(const QString &path);
    QSqlDatabase &getDatabase();

private:
    QSqlDatabase db;

    bool initTables();
    bool ensureColumn(const QString &table, const QString &column, const QString &ddl);
};
