#include "pagehome.h"
#include "ui_pagehome.h"

PageHome::PageHome(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PageHome)
{
    ui->setupUi(this);

    /*---------设置文字框----------------*/
    ui->textCard->setTitle("文字描述");
    ui->textCard->setFixedWidth(760);

    /*----------设置四个卡片------------*/
    card1 = new QWidget;
    card2 = new QWidget;
    card3 = new QWidget;
    card4 = new QWidget;
    card5 = new QWidget;
    card6 = new QWidget;
    card7 = new QWidget;
    card8 = new QWidget;

    list << card1 << card2 << card3 << card4 <<
            card5 << card6 << card7 << card8;

    for (int i=0; i<4; i++) {
        countBox("../VoicePrint/image/icon/png_blade.png",
                 "风机叶片",
                 "#F88397",
                 225,120);
    }
    ui->cardLayout->setVerticalSpacing(25);
    ui->cardLayout->setContentsMargins(10,10,0,20);

    /*-------------设置图片--------------*/

    ui->pic->setPixmap(QPixmap("../VoicePrint/image/icon/wind_turbine.png"));
    ui->pic->setScaledContents(true);
    ui->pic->setMinimumSize(350, 620);
}


void PageHome::countBox(
                       QString logo="../VoicePrint/image/icon/png_blade.png",
                       QString title="风机叶片",
                       QString color="#F88397",
                       int all=0,
                       int normal=0)
{
    QWidget *testWidget = list[count];
    testWidget->setObjectName("testWidget");
    testWidget->setProperty("class", "border_radius");
    testWidget->setStyleSheet(".border_radius{"
                              "background-color: white;"
                              "border-radius: 10px;"
                              "}");
    testWidget->setFixedSize(350, 130);
    QGraphicsDropShadowEffect *testWidgetShadow = new QGraphicsDropShadowEffect(testWidget);
    testWidgetShadow->setColor(QColor("#CCCCCC"));
    testWidgetShadow->setBlurRadius(15);
    testWidgetShadow->setOffset(0, 0);
    testWidget->setGraphicsEffect(testWidgetShadow);
    SampleCount *blade = new SampleCount;
    blade->setAttribute(logo, title, color, all, normal);
    ui->cardLayout->addWidget(testWidget, count/2, count%2, 1, 1, Qt::AlignLeft);  // 设置文字描述框占比
    QHBoxLayout *mini_layout = new QHBoxLayout(testWidget);
    mini_layout->addWidget(blade, Qt::AlignLeft);
    mini_layout->setMargin(0);
    count++;
}

void PageHome::resizeEvent(QResizeEvent *)
{
    int textWid = this->width() * 0.65;
    int cardWid = textWid / 2 - 22;
    int cardHeight = cardWid * 130 /360;
    for (int i=0; i<count; i++) {
        list[i]->setFixedSize(cardWid,cardHeight);
    }
    ui->textCard->setFixedWidth(textWid);
}

PageHome::~PageHome()
{
    delete ui;
}
