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
//    PageHome *homeWT;
    PageTwo *bladePage;
    NavigationBar *nav;
    sql tempSql;
    QString path;
    QList<PageTwo*> categorySubList;
    QList<QString> categorySubTextList;
    QList<PageHome*> categoryPriList;
    QList<QString> categoryPriTextList;
    QMap<QString, QChar> logoList;


    bool isWinMax=false;
    bool mouse_press=false;
    QPoint pos;
    void resizeEvent(QResizeEvent*);
    void addCategorySub(PageTwo *page, const QString name, const QString imageURL);
    void addCategoryPri(PageHome *page, const QList<QString> subList,
                        const QString imageURL="../VoicePrint/image/icon/wind_turbine.png");
    void switchCategorySub(PageTwo *page);
    void switchCategoryPri(PageHome *page);

signals:

};

#endif // MAINWINDOW_H
