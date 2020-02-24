#include "pagetwo.h"
#include "ui_pagetwo.h"

PageTwo::PageTwo(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PageTwo)
{
    ui->setupUi(this);

    /*定义*/

    /*设置属性*/
    ui->cardFFT->setTitle("FFT");
    ui->cardFFT->setMiniSize(270-5, 245-20);
//    ui->cardFFT->setiSize(270-5, 245-20);
    connect(ui->cardFFT, &CardTag::currentSize, this, [=](int wid, int hei){
        qDebug() << "尺寸:" << wid << hei;
//        ui->cardFFT->setMiniSize(wid-20, hei-20);
    });
//    qDebug() << "宽：" << ui->cardFFT->frameSize();
//    qDebug() << "高：" << ui->cardFFT->height();

    ui->cardTimeFre->setTitle("时频图");
    ui->cardTimeFre->setMiniSize(270-5, 245-20);

    ui->cardTime->setTitle("时域波形");
    ui->cardTime->setMiniSize(555-5, 250-22);

    ui->cardPic->setTitle("图片");
    ui->cardPic->setMiniSize(540-5, 210-15);

    ui->cardList->setTitle("音频列表");
    ui->cardList->setMiniSize(540-5, 290-25);


}

void PageTwo::resizeEvent(QResizeEvent *)
{
    qDebug()<< "pageTwo：" << size();
}


PageTwo::~PageTwo()
{
    delete ui;
}
