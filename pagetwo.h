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
#include <QImage>
#include <QPixmap>
#include <QRgb>
#include <float.h>
#include <QTimer>
#include <QDateTime>
//#include <sqlconnection.h>
#include <QTableView>
#include <QSqlTableModel>
#include <QSqlDatabase>
#include <sql.h>
#include <QItemSelectionModel>
#include <QModelIndex>


QT_CHARTS_USE_NAMESPACE

namespace Ui {
class PageTwo;
}

class PageTwo : public QWidget
{
    Q_OBJECT

public:
    explicit PageTwo(QWidget *parent = nullptr);
    void showDBS(QSqlDatabase db, const QString categorySub);
    void showPixmap(const QString str);
    void resetPlayer();
    void updateDatabase();
    QString databasePath;
    ~PageTwo();

protected:
    void dragEnterEvent(QDragEnterEvent *event);
    void dropEvent(QDropEvent *event);
    bool eventFilter(QObject *watched, QEvent *event);

private:
    Ui::PageTwo *ui;
    QGridLayout *mainLayout;
    CardTag *cardFFT;
    QLabel *picture;
    QLabel *specgram;
    int currentSeconds; //当前播放到第几秒
    bool isPlay;
    int testMax = INT_MIN;
    int testMin = INT_MAX;
    QImage image;
    QPixmap *pixmap;
    QSqlQueryModel *model;
    QTableView *view;
    QChart *chart;
    QLineSeries *series;
    QChartView *chartView;
    QMediaPlayer *mplayer;
    QSqlDatabase m_db;
    QString titleName;


    int timeFreAxisXScale=0;
    int fs = 44100;
    int nfft_ = 4410;
    int imageHeight = 1100;
    double m_minBound;
    double m_maxBound;
    QList<double>fftdata;
    int currentViewRowIndex;
    double musicPercent;

    QWidget *timeScroll;
    QWidget *timeScroll2;

    QFont logoIconFont;
    QString voiceUrl;
    QList<double> hanmming;


    void resizeEvent(QResizeEvent *);
    void ReadWav (const QString fileName, QList<qint16> &data);
    void myfft(QList<qint16> &data, QList<double> &fft);
    void myfft(QList<double> &data, QList<double> &fft);
    void drawSpecgram(QImage &image, QList<qint16> &data);
    void myColorMap(int &value, QRgb &rgb);
    void getFileName(QString path);

signals:
    void dropfile(QString filename);
    void clickedRefreshButton();


};

#endif // PAGETWO_H
