#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QVariant>
#include <QDateTime>

class DatabaseManager {
private:
    QSqlDatabase db;
    DatabaseManager(); // Constructor خاص لمنع عمل كائنات متعددة

public:
    static DatabaseManager& getInstance();
    bool initialize();

    bool registerUser(const QString &username, const QString &password);
    bool loginUser(const QString &username, const QString &password);

    bool addTask(const QString &title, const QString &status, const QDateTime &dateTime, const QString &username);
    QSqlQuery getTasks(const QString &username);
};

#endif // DATABASEMANAGER_H