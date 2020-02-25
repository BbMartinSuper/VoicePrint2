#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVBoxLayout>
#include <QWidget>
#include <QPaintEvent>
#include <QPainter>
#include <QFont>
#include <QString>
#include <QPainterPath>
#include <QRect>
#include <QFontDatabase>
#include "navigationbar.h"
#include "pageone.h"
#include "pagetwo.h"


namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    int logoFontId;
    PageOne *homeWT;
    PageTwo *bladePage;
    NavigationBar *nav;

    void resizeEvent(QResizeEvent*);

signals:

};

#endif // MAINWINDOW_H
