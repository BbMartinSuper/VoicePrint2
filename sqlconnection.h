#ifndef SQLCONNECTION_H
#define SQLCONNECTION_H

#endif // SQLCONNECTION_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QDebug>
#include <QApplication>

static bool creatConnection()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "voicePrint");
    db.setDatabaseName("voicePrint_db.db");    //如果本目录下没有该文件,则会在本目录下生成,否则连接该文件
    qDebug() << QApplication::applicationDirPath();
    if (!db.open())
    {
        qDebug() << "Cannot open database. 无法打开数据库。";
        return false;
    }
//    QSqlQuery query(db);
    /*新建表*/
//    if(query.exec("CREATE TABLE blades"
//                  "(id INTEGER PRIMARY KEY AUTOINCREMENT,"
//                  "date DATE,"
//                  "info VARCHAR,"
//                  "isNormal BOOLEAN,"
//                  "duration INT,"
//                  "fs INT,"
//                  "machine VARCHAR,"
//                  "url VARCHAR)")){
//        qDebug() << "创建表成功";
//    }
//    else {
//        qDebug() <<"创建表失败";
//    }
//    /*插入数据*/
//    if(query.exec("INSERT INTO blades(date, info, isNormal, duration, fs, machine, url) "
//                  "VALUES ('2000-02-27', '扫风声', 'true', 11000, 44100, '海子洼A02', 'D:\\Code\\QT\\VoicePrint2\\wav\\blades\\A01-20190723023428.wav')")) qDebug()<< "插入成功！";
//    else qDebug() << "插入失败！";

    return true;

};
