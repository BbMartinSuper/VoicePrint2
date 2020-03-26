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
#include <QSqlQuery>

namespace Ui {
class PageHome;
}

class PageHome : public QWidget
{
    Q_OBJECT

public:
    explicit PageHome(QWidget *parent = nullptr);
    void countBox(QString title);
    void updateDatabase();
    QMap<QString, QChar> logoList;
    QSqlQuery query;
    QString imageURL;
    ~PageHome();

protected:
    void resizeEvent(QResizeEvent *);


private:
    Ui::PageHome *ui;

    QGridLayout *cardLayout;
    QList<QWidget*> widgetList;
    QList<QString> circleList;
    QList<QString> colorList;
    QList<QString> titleList;
    QList<SampleCount*> countList;
    QWidget *card1, *card2, *card3, *card4, *card5, *card6, *card7, *card8;
    SampleCount *count1, *count2, *count3, *count4, *count5, *count6, *count7, *count8;
    int count=0;

};

#endif // PAGEHOME_H
