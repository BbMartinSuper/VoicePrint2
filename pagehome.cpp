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
    bladeCard = new QWidget;
    pitchCard = new QWidget;
    yawCard = new QWidget;
    gearCard = new QWidget;

    countBox(bladeCard,"../VoicePrint/image/icon/png_blade.png",
             "风机叶片",
             "#F88397",
             225,120,0,0);
    countBox(pitchCard,"../VoicePrint/image/icon/png_var_pitch.png",
             "变桨系统",
             "#31CDCC",
             225,120,0,1);
    countBox(yawCard, "../VoicePrint/image/icon/png_yaw.png",
             "偏航系统",
             "#Fda15e",
             110,20,1,0);
    countBox(gearCard, "../VoicePrint/image/icon/png_gear.png",
             "主齿轮箱",
             "#829DE0",
             0,0,1,1);
    ui->cardLayout->setVerticalSpacing(25);
    ui->cardLayout->setContentsMargins(10,10,0,20);

    /*-------------设置图片--------------*/

    ui->pic->setPixmap(QPixmap("../VoicePrint/image/icon/wind_turbine.png"));
    ui->pic->setScaledContents(true);
    ui->pic->setMinimumSize(350, 620);
//    ui->pic->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

}


void PageHome::countBox(QWidget *testWidget,
                       QString logo="../VoicePrint/image/icon/png_blade.png",
                       QString title="风机叶片",
                       QString color="#F88397",
                       int all=0,
                       int normal=0,
                       int row=0,
                       int col=0)
{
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
    ui->cardLayout->addWidget(testWidget, row, col, 1, 1, Qt::AlignLeft);  // 设置文字描述框占比
    QHBoxLayout *mini_layout = new QHBoxLayout(testWidget);
    mini_layout->addWidget(blade, Qt::AlignLeft);
    mini_layout->setMargin(0);
}

void PageHome::resizeEvent(QResizeEvent *)
{
    int textWid = this->width() * 0.65;
    int cardWid = textWid / 2 - 22;
    int cardHeight = cardWid * 130 /360;
    qDebug() << "text：" << textWid;
    qDebug() << "card：" << cardWid;
    bladeCard->setFixedSize(cardWid, cardHeight);
    pitchCard->setFixedSize(cardWid, cardHeight);
    yawCard->setFixedSize(cardWid, cardHeight);
    gearCard->setFixedSize(cardWid, cardHeight);
    ui->textCard->setFixedWidth(textWid);
}

PageHome::~PageHome()
{
    delete ui;
}
