#ifndef CARDTAG_H
#define CARDTAG_H

#include <QWidget>
#include <QGraphicsDropShadowEffect>
#include <QGridLayout>
#include <QLabel>
#include <QFont>
#include <QFontDatabase>
#include <QSizePolicy>
#include <QSize>
#include <QDebug>

class CardTag : public QWidget
{
    Q_OBJECT
public:
    explicit CardTag(QWidget *parent = nullptr);
    void setTitle(const QString &text);
    void setMiniSize(const int &width, const int &height);
    void resizeEvent(QResizeEvent *);
    void isTitleBarVisible(bool visible);

private:
    QGridLayout *mini_layout;
    QWidget *testWidget;
    QLabel *p_titleLogo;
    QLabel *p_titleBar;
    QString title;
    int currentWidth;
    int currentHeight;


signals:
    void currentSize(int height, int width);

public slots:
};

#endif // CARDTAG_H
