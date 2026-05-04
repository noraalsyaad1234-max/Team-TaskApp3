#include "databasemanager.h"
#include <QSqlError>
#include <QDebug>

DatabaseManager::DatabaseManager() {
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("teamtask.db");
}

DatabaseManager& DatabaseManager::getInstance() {
    static DatabaseManager instance;
    return instance;
}

bool DatabaseManager::initialize() {
    if (!db.open()) {
        qDebug() << "Error opening database:" << db.lastError().text();
        return false;
    }

    QSqlQuery query;
    // إنشاء جدول المستخدمين
    if (!query.exec("CREATE TABLE IF NOT EXISTS users ("
                    "username TEXT PRIMARY KEY, "
                    "password TEXT)")) {
        qDebug() << "Error creating users table:" << query.lastError().text();
    }

    // إنشاء جدول التاسكات
    if (!query.exec("CREATE TABLE IF NOT EXISTS tasks ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "title TEXT, "
                    "status TEXT, "
                    "datetime TEXT, "
                    "username TEXT)")) {
        qDebug() << "Error creating tasks table:" << query.lastError().text();
    }
    return true;
}

bool DatabaseManager::registerUser(const QString &username, const QString &password) {
    QSqlQuery query;
    query.prepare("INSERT INTO users (username, password) VALUES (:u, :p)");
    query.bindValue(":u", username);
    query.bindValue(":p", password);
    return query.exec();
}

bool DatabaseManager::loginUser(const QString &username, const QString &password) {
    QSqlQuery query;
    query.prepare("SELECT * FROM users WHERE username = :u AND password = :p");
    query.bindValue(":u", username);
    query.bindValue(":p", password);
    if (query.exec() && query.next()) return true;
    return false;
}

bool DatabaseManager::addTask(const QString &title, const QString &status, const QDateTime &dateTime, const QString &username) {
    QSqlQuery query;
    query.prepare("INSERT INTO tasks (title, status, datetime, username) VALUES (:t, :s, :dt, :u)");
    query.bindValue(":t", title);
    query.bindValue(":s", status);
    query.bindValue(":dt", dateTime.toString("yyyy-MM-dd hh:mm AP"));
    query.bindValue(":u", username);
    return query.exec();
}

QSqlQuery DatabaseManager::getTasks(const QString &username) {
    QSqlQuery query;
    query.prepare("SELECT * FROM tasks WHERE username = :u");
    query.bindValue(":u", username);
    query.exec();
    return query;
}