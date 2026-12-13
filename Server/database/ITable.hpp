#ifndef ITABLE_H
#define ITABLE_H

class DatabaseManager;

class ITable
{
public:
    explicit ITable(DatabaseManager *db);

private:
    DatabaseManager *_db;
};

#endif
