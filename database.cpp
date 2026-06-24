#include "database.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

QSqlDatabase Database::db;

bool Database::connectDatabase()
{
    if (QSqlDatabase::contains("qt_sql_default_connection"))
    {
        db = QSqlDatabase::database("qt_sql_default_connection");
    }
    else
    {
        db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName("students.db");
    }

    if (!db.open())
    {
        qDebug() << "Database Error:" << db.lastError().text();
        return false;
    }

    QSqlQuery query;

    query.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "student_id TEXT PRIMARY KEY,"
        "student_name TEXT NOT NULL,"
        "department TEXT NOT NULL"
        ");"
        );

    return true;
}
