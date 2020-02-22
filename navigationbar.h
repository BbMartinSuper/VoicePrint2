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



class NavigationBar : public QWidget
{
    Q_OBJECT
public:
    explicit NavigationBar(QWidget *parent = nullptr);
    void addItem(const QList<QString> &titleList);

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

    /*关于字体设置*/
    int logoFontId;
    QFont itemFont;
    QList<QChar> logoList;
    QString logoFontName;
    QFont logoIconFont;

    /*关于节点标记*/
    QList<QString> listItems;   // 当前选中的位置（数字）
    QList<QString> fatherItems;  // 父节点合集
    QMap<QString, bool> isUnfold;

    QString currentItem;  // 当前选中的标签（文字）
    int currentIndex;  // 当前选中的标签（数字）

signals:
    void currentIndexChanged(int &index);
    void currentItemChanged(QString &item);

public slots:
};

#endif // NAVIGATIONBAR_H
