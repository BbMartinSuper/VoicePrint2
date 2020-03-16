#ifndef NAVIGATIONBAR_H
#define NAVIGATIONBAR_H

#include <QWidget>
#include <QPaintEvent>
#include <QPainter>
#include <QFont>
#include <QString>
#include <QPainterPath>
#include <QRect>
#include <QFontDatabase>
#include <QMap>
#include <QDebug>



class NavigationBar : public QWidget
{
    Q_OBJECT
public:
    explicit NavigationBar(QWidget *parent = nullptr);
    void addItem(const QList<QString> &titleList);
    void setWidth(int &wid);

protected:
    void paintEvent(QPaintEvent *);
    void mouseMoveEvent(QMouseEvent *);
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);

private:
    /*关于图形设置*/
    QString backgroundColor;
    QString selectedColor;
    int rowHeight;
    int navWidth;

    /*关于字体设置*/
    int logoFontId;
    QFont itemFont;
    QMap<QString, QChar> logoList;
    QString logoFontName;
    QFont logoIconFont;

    /*关于节点标记*/
    QList<QString> listItems;   // 要画的列表
    QList<QString> fatherItems;  // 父节点合集
    QMap<QString, bool> isUnfold;  // 父节点是否展开
    QMap<QString, QList<QString>> childrenItems; // 记录每个父节点拥有哪些子节点
    int init=0;
    int allHeight=0;

    QString currentItem;  // 当前选中的标签（文字）
    int currentIndex;  // 当前选中的标签（数字）
    int lastIndex;

signals:
    void currentItemChanged(QString &item);

public slots:
};

#endif // NAVIGATIONBAR_H
