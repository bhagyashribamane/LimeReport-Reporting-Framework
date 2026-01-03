#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H
#include <QObject>
#include<QSqlDatabase>
#include<QSqlQuery>
#include<QSqlError>

class DatabaseManager : public QObject
{
    Q_OBJECT
public:
    explicit DatabaseManager(QObject *parent = nullptr);
    bool opendatabase();
    int insertData(QByteArray Profile, const QString EmpId, QString EmpName , QString Designation , QDate JoiningDate);

private:
    QSqlDatabase db;
};

#endif // DATABASEMANAGER_H
