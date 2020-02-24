#ifndef PAGETWO_H
#define PAGETWO_H

#include <QWidget>
#include <cardtag.h>
#include "QGridLayout"
#include <QString>
#include <QDebug>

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

    void resizeEvent(QResizeEvent *);

};

#endif // PAGETWO_H
