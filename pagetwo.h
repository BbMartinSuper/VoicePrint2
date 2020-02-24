#ifndef PAGETWO_H
#define PAGETWO_H

#include <QWidget>
#include <cardtag.h>
#include "QGridLayout"
#include <QString>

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

};

#endif // PAGETWO_H
