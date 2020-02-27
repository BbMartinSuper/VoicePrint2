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

    /*设置属性*/
    titleText = "风机叶片";
    allCount = 225;
    normalCount = 200;
    typeColor = "#F88397";
    logoPath = "../VoicePrint/image/icon/png_blade.png";


}


void SampleCount::setAttribute(QString logo, QString title, QString color, int all, int normal)
{
    titleText = title;
    allCount = all;
    normalCount = normal;
    logoPath = logo;
    typeColor = color;

}


void SampleCount::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
    painter.setRenderHint(QPainter::TextAntialiasing, true);
    /*画Logo*/
    QPixmap logo;
    logo.load(logoPath);
    painter.drawPixmap(20, 20, (int)logo.width()*0.75, (int)logo.height()*0.75, logo);
    /*画标题*/
    painter.setPen(QColor("#212121"));
    painter.setFont(titleFont);
    painter.drawText(QRect(110, 21, 100, 30), Qt::AlignLeft, titleText);
    /*画数量*/
    painter.setFont(numberFont);
    painter.drawText(QRect(110, 39, 100, 57), Qt::AlignLeft, QString::number(allCount));
    /*画百分比条-彩色*/
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(typeColor));
    painter.drawRect(QRect(22, 95, width()-44, 1));
    painter.drawEllipse(QPoint(135, 114), 3, 3);
    /*画百分比条-灰色*/
    painter.setBrush(QColor("#AFAFAF"));
    if (allCount!=0) {
        length = (double)normalCount/(double)allCount * (double)(width()-44);
    }
    else {
        length = width()-44;
    }
    //    double length = (width()-44)*(normalCount/allCount);
//    qDebug()<< length;
    painter.drawRect(QRect(22, 95, int(length), 1));
    painter.setFont(discribeFont);
    painter.drawEllipse(QPoint(30, 114), 3, 3);
    /*画正常和故障的数量*/
    painter.setPen(QColor("#676566"));
    painter.drawText(QRect(45, 104, 100, 24), Qt::AlignLeft, tr("正常 %1").arg(normalCount));
    painter.drawText(QRect(150, 104, 60, 24), Qt::AlignLeft, tr("故障 %1").arg(allCount - normalCount));

}
