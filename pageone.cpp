#include "pageone.h"

PageOne::PageOne(QWidget *parent) : QWidget(parent)
{

    QFont logoFont;
    int logoFontId = QFontDatabase::addApplicationFont("../VoicePrint/image/font/fonts/icomoon.ttf");
    QString logoFontName = QFontDatabase::applicationFontFamilies(logoFontId).at(0);
    logoFont = QFont(logoFontName);
    logoFont.setPixelSize(22);


    layout = new QGridLayout(this);
//    setMinimumSize(width(), height());
//    setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::MinimumExpanding);
    setContentsMargins(0,20,10,10);

    bladeCard = new QWidget;
    pitchCard = new QWidget;
    yawCard = new QWidget;
    gearCard = new QWidget;

    /*添加四个小按钮*/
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

    /*--------------------------------------添加图片------------------------------------------*/
    QLabel *WTlabel = new QLabel;
    layout->addWidget(WTlabel, 0, 2, 3, 1, Qt::AlignLeft);  // 风机图片：从第0行第2列开始，占3行2列
    WTlabel->setText("这里是一张图片");
    QPixmap picture;
    picture.load("../VoicePrint/image/icon/wind_turbine.png");
    WTlabel->setPixmap(picture);
    WTlabel->setScaledContents(true);
    WTlabel->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);

    /*------------------------------------添加文字框------------------------------------------*/
    testWidget = new QWidget(this);
    testWidget->setObjectName("testWidget");
    testWidget->setProperty("class", "border_radius");
    testWidget->setStyleSheet(".border_radius{"
                              "background-color: white;"
                              "border-radius: 10px;"
                              "}");
    QGraphicsDropShadowEffect *testWidgetShadow = new QGraphicsDropShadowEffect(testWidget);
    testWidgetShadow->setColor(QColor("#CCCCCC"));
    testWidgetShadow->setBlurRadius(15);
    testWidgetShadow->setOffset(0, 0);
    testWidget->setGraphicsEffect(testWidgetShadow);
    testWidget->setMinimumSize(730, 234);
//    testWidget->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::MinimumExpanding);
    layout->addWidget(testWidget, 2, 0, 1, 2, Qt::AlignLeft);  // 文字描述：从第2行第0列开始，占1行2列

    QGridLayout *mini_layout = new QGridLayout(testWidget);
    p_titleLogo = new QLabel;
    p_titleLogo->setFont(logoFont);
    p_titleLogo->setText(QChar(0xe90b));
    p_titleLogo->setStyleSheet("color: #3890e7");
    mini_layout->addWidget(p_titleLogo, 0, 0, Qt::AlignLeft|Qt::AlignTop);
    p_titleBar = new QLabel;
    p_titleBar->setFont(QFont("微软雅黑", 10));
    p_titleBar->setText("文字描述");
    mini_layout->addWidget(p_titleBar, 0 ,1, Qt::AlignLeft|Qt::AlignTop);  //文字描述里内容的对齐方式
    mini_layout->setMargin(20); // 文字描述里内容之间的 空隙
    mini_layout->setSpacing(10);
    mini_layout->setAlignment(Qt::AlignLeft);

//    layout->setRowStretch(0, 3);
//    layout->setRowStretch(1, 3);
//    layout->setRowStretch(2, 2);
//    layout->setColumnStretch(0, 5);
//    layout->setColumnStretch(1, 5);
//    layout->setColumnStretch(2, 2);
    layout->setSpacing(30);


}

void PageOne::countBox(QWidget *testWidget,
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
    blade = new SampleCount;
    blade->setAttribute(logo, title, color, all, normal);
    layout->addWidget(testWidget, row, col, 1, 1, Qt::AlignLeft);  // 设置文字描述框占比
    QHBoxLayout *mini_layout = new QHBoxLayout(testWidget);
    mini_layout->addWidget(blade, Qt::AlignLeft);
    mini_layout->setMargin(0);
}


void PageOne::paintEvent(QPaintEvent*)
{
//    QPainter painter(this);
//    painter.setRenderHint(QPainter::Antialiasing, true);

//    // Draw background color.
//    painter.setPen(Qt::NoPen);
//    painter.setBrush(QColor("#FFFFFF"));
//    painter.drawRect(rect());
}

void PageOne::resizeEvent(QResizeEvent *)
{
    int w = this->width()*0.3;
    int h = w * 130/350;
    bladeCard->setFixedSize(w, h);
    pitchCard->setFixedSize(w, h);
    yawCard->setFixedSize(w, h);
    gearCard->setFixedSize(w, h);
    int w2 = pitchCard->x() + pitchCard->width() - 10;
    qDebug()<< "blade的起点：" <<bladeCard->pos();
    qDebug()<< "pitch的宽：" << pitchCard->pos();
    testWidget->setFixedWidth(w2);
    testWidget->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);

}
