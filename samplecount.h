#ifndef SAMPLECOUNT_H
#define SAMPLECOUNT_H

#include <QObject>
#include <QWidget>
#include <QGraphicsDropShadowEffect>
#include <QHBoxLayout>
#include <QPaintEvent>
#include <QPainter>
#include <QPixmap>
#include <QRectF>
#include <QFont>
#include <QPainterPath>
#include <QColor>
#include <QDebug>

class SampleCount : public QWidget
{
    Q_OBJECT
public:
    explicit SampleCount(QWidget *parent = nullptr);
    void setAttribute(QString logo, QString title, QString color, int all, int normal);

protected:
    void paintEvent(QPaintEvent*);
    void resizeEvent(QResizeEvent *);

private:
    QWidget *canvas;
    QFont titleFont;
    QFont numberFont;
    QFont discribeFont;

    /*属性*/
    QString titleText;
    int allCount;
    int normalCount;
    QString typeColor;
    QString logoPath;
    int marginTop;
    int marginLeft;


    double length;


signals:

public slots:
};

#endif // SAMPLECOUNT_H
