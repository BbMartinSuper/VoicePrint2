#include "navigationbar.h"

NavigationBar::NavigationBar(QWidget *parent) : QWidget(parent)
{
    setMinimumWidth(180);
    backgroundColor = "#F0F0F0"; //f0f0f0
    selectedColor = "#4EA0EA"; //4ea0ea
    rowHeight = 42;
    currentIndex = 0;

    /**设置字体**/
    itemFont.setFamily("微软雅黑");
    itemFont.setPixelSize(15);
    logoFontId = QFontDatabase::addApplicationFont("..\\VPsystem\\resource\\font\\icomoon.ttf");
    logoFontName = QFontDatabase::applicationFontFamilies(logoFontId).at(0);
    logoIconFont = QFont(logoFontName);
    logoIconFont.setPointSize(11);
    logoList = {0xe908, 0xe901, 0xe90a, 0xe906, 0xe908, 0xe908};

}

void NavigationBar::addItem(const QList<QString> &titleList)
{
    fatherItems << titleList[0];
    for (int i=0; i<titleList.size(); i++)
    {
        listItems << titleList[i];
    }
    listItems << "empty";

}


void NavigationBar::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);  //打开渲染反锯齿设置
    //绘制导航栏背景颜色
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(backgroundColor));
    painter.drawRect(QRect(0, 0, width(), height()));
    //painter.drawRect(rect());  //使用当前的画笔和画刷绘制矩形


    // 画每个小格子
    int count = 0;
    int logoCount = 0;
    for (const QString &str : listItems) {
        if (str=="empty") {
            ++count;
            continue;
        }
        //        QPainterPath itemPath;
        //        itemPath.addRect(QRect(0, count * rowHeight, width(), rowHeight));
        //        painter.fillPath(itemPath, QColor(backgroundColor));
        //        painter.setFont(itemFont);
        painter.setRenderHint(QPainter::Antialiasing, true);
        if (count==currentIndex) {
            QPainterPath itemPath;
            itemPath.addRoundedRect(12, count * rowHeight+24, 155, 33, 7, 7);
//            itemPath.addRect(QRect(0, count * rowHeight+20, width(), rowHeight));
            painter.fillPath(itemPath, QColor(selectedColor));
            painter.setFont(itemFont);
        }
        if (fatherItems.contains(str)) {
            if (count==currentIndex) painter.setPen("#FFFFFF");
            else painter.setPen("#9F9F9F");
            painter.setFont(itemFont);
            painter.drawText(QRect(30, count * rowHeight+20, width()-30, rowHeight), Qt::AlignVCenter | Qt::AlignLeft, str);
        }
        else {
            if (count==currentIndex) painter.setPen("#FFFFFF");
            else painter.setPen("#1A1718");
            painter.setFont(QFont("微软雅黑", 11));
            painter.drawText(QRect(20, count * rowHeight+20, width()-20, rowHeight), Qt::AlignVCenter | Qt::AlignHCenter, str);
            painter.setFont(logoIconFont);
            painter.drawText(QRect(30, count * rowHeight+20, width()-30, rowHeight), Qt::AlignVCenter | Qt::AlignLeft, QChar(logoList[logoCount++]));
        }
        ++count;
    }

}

void NavigationBar::mouseMoveEvent(QMouseEvent *e)
{
    if (e->y() / rowHeight < listItems.count()) {
        // qDebug() << e->y() / rowHeight;
    }
}

void NavigationBar::mousePressEvent(QMouseEvent *e)
{
    if (e->y() / rowHeight < listItems.count()) {
        currentIndex = (e->y() - 20) / rowHeight ;
        currentItem = listItems[currentIndex];
        emit currentIndexChanged(currentIndex);
        emit currentItemChanged(currentItem);
        update();
    }
}

void NavigationBar::mouseReleaseEvent(QMouseEvent *e)
{
    Q_UNUSED(e);
}
