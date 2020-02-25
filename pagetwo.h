#ifndef PAGETWO_H
#define PAGETWO_H

#include <QWidget>
#include <cardtag.h>
#include "QGridLayout"
#include <QString>
#include <QDebug>
#include <QMediaPlayer>
#include <QtEndian>
#include <QDebug>
#include <QFile>
#include <QDataStream>
#include <QChart>
#include <fftw3.h>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <qmath.h>
#include <QValueAxis>

namespace Ui {
class PageTwo;
}

class PageTwo : public QWidget
{
    Q_OBJECT

public:
    explicit PageTwo(QWidget *parent = nullptr);
    ~PageTwo();

private:
    Ui::PageTwo *ui;
    QGridLayout *mainLayout;
    CardTag *cardFFT;
    QLabel *picture;



    QList<qint16> mydata;  // 声音波形文件


    void resizeEvent(QResizeEvent *);
    void ReadWav (const QString fileName);

};

#endif // PAGETWO_H
