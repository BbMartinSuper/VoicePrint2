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
#include "pagehome.h"
#include <QMouseEvent>
#include <QGraphicsDropShadowEffect>


namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void mouseDoubleClickEvent(QMouseEvent *event);
    void mousePressEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);

private slots:
    void onClicked();

private:
    Ui::MainWindow *ui;
    int logoFontId;
    PageHome *homeWT;
    PageTwo *bladePage;
    NavigationBar *nav;


    bool isWinMax=false;
    bool mouse_press=false;
    QPoint pos;
    void resizeEvent(QResizeEvent*);

signals:

};

#endif // MAINWINDOW_H
