#include "mainwindow.h"
#include <QApplication>

QT_CHARTS_USE_NAMESPACE

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.setWindowTitle("声纹智能监测系统");
    w.show();

    return a.exec();
}
