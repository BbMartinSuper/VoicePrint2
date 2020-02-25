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
#include <QDragEnterEvent>
#include <QMimeData>

namespace Ui {
class PageTwo;
}

class PageTwo : public QWidget
{
    Q_OBJECT

public:
    explicit PageTwo(QWidget *parent = nullptr);
    ~PageTwo();

protected:
    void dragEnterEvent(QDragEnterEvent *event);
    void dropEvent(QDropEvent *event);

private:
    Ui::PageTwo *ui;
    QGridLayout *mainLayout;
    CardTag *cardFFT;
    QLabel *picture;


    QString voiceUrl;
    QList<qint16> mydata;  // 声音波形文件


    void resizeEvent(QResizeEvent *);
    void ReadWav (const QString fileName);
    void myfft(QList<qint16> &data, QList<double> &fft);

signals:
    void dropfile(QString filename);

};

#endif // PAGETWO_H
