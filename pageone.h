#ifndef PAGEONE_H
#define PAGEONE_H

#include <QWidget>
#include <QGridLayout>
#include <QLabel>
#include <QString>
#include "navigationbar.h"
#include <QPaintEvent>
#include <QPainter>
#include <QSizePolicy>
#include <QRect>
#include <QGraphicsDropShadowEffect>
#include <QColor>
#include <QGraphicsBlurEffect>
#include <samplecount.h>
#include <QFont>
#include <QChar>
//#include <QMediaPlayer>

class PageOne : public QWidget
{
    Q_OBJECT
public:
    explicit PageOne(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *);
    void resizeEvent(QResizeEvent *);


private:
    QLabel *m_text;
    QWidget *testWidget;
    SampleCount *blade;
    QGridLayout *layout;
    QLabel *p_titleBar;
    QLabel *p_titleLogo;

    QWidget *bladeCard;
    QWidget *pitchCard;
    QWidget *yawCard;
    QWidget *gearCard;

    void countBox(QWidget *testWiget, QString logo, QString title, QString color, int all,
                  int normal, int row, int col);

signals:

public slots:
};

#endif // PAGEONE_H
