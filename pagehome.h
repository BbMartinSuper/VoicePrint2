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
    void countBox(QString logo,
                  QString title,
                  QString color,
                  int all,
                  int normal);
    ~PageHome();

protected:
    void resizeEvent(QResizeEvent *);


private:
    Ui::PageHome *ui;


    QList<QWidget*> list;
    QWidget *card1, *card2, *card3, *card4, *card5, *card6, *card7, *card8;

    int count=0;

};

#endif // PAGEHOME_H
