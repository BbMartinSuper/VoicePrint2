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



class NavigationBar : public QWidget
{
    Q_OBJECT
public:
    explicit NavigationBar(QWidget *parent = nullptr);
    void addItem(const QList<QString> &titleList);
    QString currentItem;

protected:
    void paintEvent(QPaintEvent *);
    void mouseMoveEvent(QMouseEvent *);
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);

private:
    QString backgroundColor;
    QString selectedColor;
    int rowHeight;
    QList<QString> listItems;
    QList<QString> fatherItems;
    int currentIndex;
    QFont itemFont;
    QList<QChar> logoList;
    int logoFontId;
    QString logoFontName;
    QFont logoIconFont;

signals:
    void currentIndexChanged(int &index);
    void currentItemChanged(QString &item);

public slots:
};

#endif // NAVIGATIONBAR_H
