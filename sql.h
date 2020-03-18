#ifndef SQL_H
#define SQL_H
#include<QString>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QDebug>
#include <QApplication>
#include <QFile>
#include <QDir>
#include <QFileInfo>
#include <QDebug>

class sql
{
public:
    sql();
    bool creatConnection();
    void getFileName(QString path);
    QSqlDatabase tempDb;
    QSqlQuery query;


private:
};

//extern QSqlDatabase tempDb;


#endif // SQL_H
