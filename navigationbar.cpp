#include "navigationbar.h"

NavigationBar::NavigationBar(QWidget *parent) : QWidget(parent)
{
    navWidth = 180;
    setMinimumWidth(navWidth);
    backgroundColor = "#F0F0F0"; //f0f0f0
    selectedColor = "#4EA0EA"; //4ea0ea
    rowHeight = 42;
    currentIndex = 0;  // 默认最开始显示的页面index
    lastIndex = currentIndex;

    /**设置字体**/
    itemFont.setFamily("微软雅黑");
    itemFont.setPixelSize(15);
    logoFontId = QFontDatabase::addApplicationFont("..\\VPsystem\\resource\\font\\icomoon.ttf");
    logoFontName = QFontDatabase::applicationFontFamilies(logoFontId).at(0);
    logoIconFont = QFont(logoFontName);
    logoIconFont.setPointSize(11);
    // logoList = {0xe908, 0xe901, 0xe90a, 0xe906, 0xe908, 0xe908};
    logoList["风机叶片"] = 0xe908;
    logoList["变桨系统"] = 0xe901;
    logoList["偏航系统"] = 0xe90a;
    logoList["主齿轮箱"] = 0xe906;
    logoList["未知分类"] = 0xe908;
    logoList["未知分类"] = 0xe908;

}

void NavigationBar::addItem(const QList<QString> &titleList)
{
    /*初始化父节点集合*/
    fatherItems << titleList[0];
    allHeight += 1;

    /*初始化childrenItems记录每个父节点拥有的子节点名字*/
    if (titleList.size()<=1){
        childrenItems.insert(titleList[0], {"NULL"});
    }
    else {
        QList<QString> childrenList = titleList;
        childrenList.removeAt(0);
        childrenItems.insert(titleList[0], childrenList);
        allHeight += titleList.size();
    }

    /*默认只展开第一个(初始化isUnfold)*/
    if (init==0) {
        isUnfold.insert(titleList[0], true);
        init++;
        // 初始化最终要画的列表
        for (int i=0; i<titleList.size(); i++)
        {
            listItems << titleList[i];
        }
        listItems << "empty";
    }
    else {
        isUnfold.insert(titleList[0], false);
        init++;
        // 初始化最终要画的列表
        listItems << titleList[0];
        listItems << "empty";
    }


}


void NavigationBar::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);  //打开渲染反锯齿设置
    //绘制导航栏背景颜色
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(backgroundColor));
    painter.drawRect(QRect(0, 0, width(), height()));
    setFixedHeight((listItems.size())*rowHeight + 50);


    /********************************* 画每个小格子 *****************************/
    int count = 0;
    painter.setRenderHint(QPainter::Antialiasing, true);
    for (const QString &str : listItems) {
        /*空的就跳过*/
        if (str=="empty") {
            ++count;
            continue;
        }
        /*绘制选中时的蓝色圆角矩形*/
        if (count==currentIndex) {
            QPainterPath itemPath;
            itemPath.addRoundedRect(12, count * rowHeight+24, width()-12-12, 33, 7, 7);
            painter.fillPath(itemPath, QColor(selectedColor));
            painter.setFont(itemFont);
        }
        /*绘制父节点的文字*/
        if (fatherItems.contains(str)) {
            if (count==currentIndex) painter.setPen("#FFFFFF");  // 选中时，字体颜色设置为白色
            else painter.setPen("#3979b2");
            painter.setFont(QFont("微软雅黑", 12));
            painter.drawText(QRect(30, count * rowHeight+20, width()-30, rowHeight), Qt::AlignVCenter | Qt::AlignLeft, str);
            /*绘制父节点是否展开时的加减号提示*/
            painter.setFont(QFont("黑体", 13));
            if (isUnfold[str]==true) {
                painter.drawText(QRect(30, count * rowHeight+20, width()-30*2, rowHeight), Qt::AlignVCenter | Qt::AlignRight, "-");
            } else {

                painter.drawText(QRect(30, count * rowHeight+20, width()-30*2, rowHeight), Qt::AlignVCenter | Qt::AlignRight, "+");
            }

        }
        /*绘制子节点的文字*/
        else {
            if (count==currentIndex) painter.setPen("#FFFFFF");  // 选中时，字体颜色设置为白色
            else painter.setPen("#1A1718");
            painter.setFont(QFont("微软雅黑", 11));
            painter.drawText(QRect(width()*0.2+35, count * rowHeight+20, width()-20, rowHeight), Qt::AlignVCenter | Qt::AlignLeft, str);
            painter.setFont(logoIconFont);
            // 子节点图标
            painter.drawText(QRect(width()*0.2, count * rowHeight+20, width()-30, rowHeight), Qt::AlignVCenter | Qt::AlignLeft, QChar(logoList[str]));
        }

        ++count;
    }

}

void NavigationBar::setWidth(int &wid)
{
    navWidth = wid;
    setFixedWidth(wid);
    update();
}

void NavigationBar::mouseMoveEvent(QMouseEvent *e)
{
    if (e->y() / rowHeight < listItems.count()) {
        // qDebug() << e->y() / rowHeight;
    }
}

void NavigationBar::mousePressEvent(QMouseEvent *e)
{
    /*鼠标捕捉当前节点位置和名字*/
    if (e->y() / rowHeight < listItems.count()) {
        currentIndex = (e->y() - 20) / rowHeight ;
        currentItem = listItems[currentIndex];
        emit currentItemChanged(currentItem);
    }
    /************************改变节点标记**********************/
    /*改变isUnfold*/
    if (lastIndex==currentIndex) { // 只有当（大于等于）第二次选中时才改变展开状态
        isUnfold[currentItem] = !isUnfold[currentItem];
    }
    /*刷新listItems*/
    listItems.clear();
    for (int i=0; i<fatherItems.size(); i++) {
        if (isUnfold[fatherItems[i]]==true) {
            listItems << fatherItems[i];
            listItems << childrenItems[fatherItems[i]];
            listItems << "empty";
        }
        else {
            listItems << fatherItems[i];
            listItems << "empty";
        }
    }


//    qDebug() << currentItem << "的父节点状态：" << isUnfold[currentItem];
    lastIndex = currentIndex;
    if (currentItem!="empty") update();
}

void NavigationBar::mouseReleaseEvent(QMouseEvent *e)
{
    Q_UNUSED(e);
}
