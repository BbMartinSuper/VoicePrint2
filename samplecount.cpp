#include "samplecount.h"

SampleCount::SampleCount(QWidget *parent) : QWidget(parent)
{
    QHBoxLayout *layout = new QHBoxLayout(this);
    canvas = new QWidget;
    layout->addWidget(canvas);
//    this->setContentsMargins(0,0,0,0);

//    this->setFixedSize(350, 130);

    /*设置字体*/
    titleFont.setFamily("微软雅黑");
    titleFont.setPixelSize(16);
    numberFont.setFamily("微软雅黑");
    numberFont.setPixelSize(36);
    numberFont.setBold(true);
    discribeFont.setFamily("微软雅黑");
    discribeFont.setPixelSize(13);
//    logoFontId = QFontDatabase::addApplicationFont(".\\image\\font\\fonts\\icomoon.ttf");
//    logoFontName = QFontDatabase::applicationFontFamilies(logoFontId).at(0);
    logoFontName = "logoFont";
    logoIconFont = QFont(logoFontName);
    logoIconFont.setPointSize(22);

    /*设置属性*/
    titleText = "风机叶片";
    allCount = 225;
    normalCount = 200;
    typeColor = "#F88397";
    logoPath = "./image/icon/png_blade.png";
    logoText = 0xe906;


}


void SampleCount::setAttribute(QString logoCircle, QString title, QString color, int all, int normal, QChar logoChar)
{
    titleText = title;
    allCount = all;
    normalCount = normal;
    logoPath = logoCircle;
    typeColor = color;
    logoText = logoChar;
    update();

}


void SampleCount::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
    painter.setRenderHint(QPainter::TextAntialiasing, true);
    /*画Logo*/
    QPixmap logo;
    logo.load(logoPath);
    painter.drawPixmap(20*marginLeft/363, 20*marginTop/130, 68*marginTop/130, 68*marginTop/130, logo);
    logoIconFont.setPointSize(21*marginLeft/363);
    painter.setFont(logoIconFont);
    painter.setPen(QColor("#FFFFFF"));
    painter.drawText(QRect(20*marginLeft/363, 20*marginTop/130, 68*marginTop/130, 68*marginTop/130), Qt::AlignCenter, QChar(logoText));
    /*画标题*/
    painter.setPen(QColor("#212121"));
    titleFont.setPixelSize(16*marginTop/130);
    painter.setFont(titleFont);
    painter.drawText(QRect(110*marginLeft/363, 21*marginTop/130, 150, 50), Qt::AlignLeft, titleText);
    /*画数量*/
    numberFont.setPixelSize(36*marginTop/130);
    painter.setFont(numberFont);
    painter.drawText(QRect(110*marginLeft/363, 39*marginTop/130, 100, 100), Qt::AlignLeft, QString::number(allCount));
    /*画百分比条-彩色*/
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(typeColor));
    painter.drawRect(QRect(22*marginLeft/363, 95*marginTop/130, width()-44, 1));
    painter.drawEllipse(QPoint(135*marginLeft/363, 114*marginTop/130), 3, 3);
    /*画百分比条-灰色*/
    painter.setBrush(QColor("#AFAFAF"));
    if (allCount!=0) {
        length = (double)normalCount/(double)allCount * (double)(width()-44);
    }
    else {
        length = width()-44;
    }
    painter.drawRect(QRect(22*marginLeft/363, 95*marginTop/130, int(length), 1));
    discribeFont.setPixelSize(13*marginTop/130);
    painter.setFont(discribeFont);
    painter.drawEllipse(QPoint(30*marginLeft/363, 114*marginTop/130), 3, 3);
    /*画正常和故障的数量*/
    painter.setPen(QColor("#676566"));
    painter.drawText(QRect(45*marginLeft/363, 104*marginTop/130, 100, 24), Qt::AlignLeft, tr("正常 %1").arg(normalCount));
    painter.drawText(QRect(150*marginLeft/363, 104*marginTop/130, 100, 24), Qt::AlignLeft, tr("故障 %1").arg(allCount - normalCount));

}


void SampleCount::resizeEvent(QResizeEvent *)
{
    marginTop = height();
    marginLeft = width();
//    qDebug()<<marginLeft;
}
