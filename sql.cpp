#include "sql.h"

sql::sql()
{
    creatConnection();

}

bool sql::creatConnection()
{
    /*--------------临时数据库-----------*/
    tempDb = QSqlDatabase::addDatabase("QSQLITE", "connection");
    tempDb.setDatabaseName(":memory:");
    if (!tempDb.open())
    {
        qDebug()<<"临时数据库打开失败啦！";
    }
//    QSqlQuery query(tempDb);
    query = QSqlQuery(tempDb);
    query.exec("CREATE TABLE form"
               "(id INTEGER PRIMARY KEY AUTOINCREMENT,"
               "categoryPri VARCHAR,"
               "categorySub VARCHAR,"
               "date DATE,"
               "info VARCHAR,"
               "isNormal VARCHAR,"
               "duration INT,"
               "fs INT,"
               "memo VARCHAR,"
               "url VARCHAR)");

    return true;
}

void sql::getFileName(QString path)
{
    /*-----------------遍历文件夹---------------*/
    QDir dir(path);
    QStringList nameFilters;
    dir.setFilter(QDir::Dirs|QDir::Files); // 保留目录和文件
    dir.setSorting(QDir::DirsFirst); //先显示目录
    QFileInfoList list = dir.entryInfoList(); //获取文件信息列表


//    QSqlDatabase tempDb = QSqlDatabase::addDatabase("temp");
//    QSqlQuery query(tempDb);

    for (int i=0; i!=list.size(); i++)
    {
        QFileInfo fileInfo = list.at(i);
        if(fileInfo.fileName()=="."|fileInfo.fileName()=="..") continue;
        if(fileInfo.isDir())
        {
            getFileName(fileInfo.filePath());
        }
        else
        {
            if (fileInfo.suffix()!="wav") continue; // 不是wav文件就不理他！

            /*------记下字段信息-----*/
            QString _validInfo = fileInfo.absoluteFilePath().section('/', -3, -1);
            QString _categoryPri = _validInfo.section('/', 0, 0);
            QString _categorySub = _validInfo.section('/', 1, 1);
            QString _filename = _validInfo.section('/', -1, -1).section('.', 0, 0);
            QString _date = _filename.section('_', 0, 0);
            QString _info = _filename.section('_', 1, 1);
            QString _isNormal = _filename.section('_', 2, 2);
            int _duration = _filename.section('_', 3, 3).toInt();
            int _fs = _filename.section('_', 4, 4).toInt();
            QString _memo = _filename.section('_', 5, 5);
            QString _url = fileInfo.absoluteFilePath();

            /*-------写进数据库-------*/
            query.exec(QString("INSERT INTO form(categoryPri, categorySub, date, info, isNormal, duration, fs, memo, url)"
                       "VALUES ('%1', '%2', '%3', '%4', '%5', %6, %7, '%8', '%9')")
                       .arg(_categoryPri)
                       .arg(_categorySub)
                       .arg(_date)
                       .arg(_info)
                       .arg(_isNormal)
                       .arg(_duration)
                       .arg(_fs)
                       .arg(_memo)
                       .arg(_url));


            //            qDebug()<<_categoryPri<<" "<<_categorySub<<" "<<_date<<_info<<_isNormal<<_duration<<_fs<<_memo<<_url;
//            qDebug() << QString("【种类】%1，%2，【日期】%3，【描述】%4，【正常吗】%5，【时长】%6，【采样率】%7，【备注】%8")
//                        .arg(_categoryPri).arg(_categorySub).arg(_date).arg(_info)
//                        .arg(_isNormal).arg(_duration).arg(_fs).arg(_memo);
        }
    }
}
