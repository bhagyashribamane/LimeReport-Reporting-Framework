#include "databasemanager.h"
#include<QDebug>
#include<QDate>
DatabaseManager::DatabaseManager(QObject *parent)
    : QObject(parent)
{
    opendatabase();
}

bool DatabaseManager::opendatabase()
{
   db=QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName("localhost");
    db.setUserName("root");
    db.setPort(3306);
    db.setPassword("Pwtech@7227");
    db.setDatabaseName("EmployeeSystem");
    db.setConnectOptions("MYSQL_OPT_SSL_MODE=DISABLED;");

    if (!db.open()) {
        qDebug() << "Not Connected" << db.lastError().text();
        return false;
    }

    qDebug() << "Database Open Successfully";
    return true;
}

int DatabaseManager::insertData(QByteArray Profile,const QString EmpId,QString EmpName,QString Designation,QDate JoiningDate)
{
    if (!db.isOpen()) {
        qDebug() << "Database is Not Open";
        return -1;
    }

    QSqlQuery query;

    query.prepare(
        "INSERT INTO EmpInfo "
        "(EmpId, ProfileImage, EmpName, Designation, JoiningDate) "
        "VALUES (:id, :profile, :name, :des, :jdate)"
        );

    query.bindValue(":id", EmpId);
    query.bindValue(":profile", Profile);
    query.bindValue(":name", EmpName);
    query.bindValue(":des", Designation);
    query.bindValue(":jdate", JoiningDate);

    if (!query.exec()) {
        qDebug() << "Insert Data Failed" << query.lastError().text();
        return -1;
    }

    return 0;
}

