#ifndef PAGEHOME_H
#define PAGEHOME_H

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

namespace Ui {
class PageHome;
}

class PageHome : public QWidget
{
    Q_OBJECT

public:
    explicit PageHome(QWidget *parent = nullptr);
    ~PageHome();

protected:
    void resizeEvent(QResizeEvent *);


private:
    Ui::PageHome *ui;


    QWidget *bladeCard;
    QWidget *pitchCard;
    QWidget *yawCard;
    QWidget *gearCard;

    void countBox(QWidget *testWidget,
                           QString logo,
                           QString title,
                           QString color,
                           int all,
                           int normal,
                           int row,
                           int col);
};

#endif // PAGEHOME_H
