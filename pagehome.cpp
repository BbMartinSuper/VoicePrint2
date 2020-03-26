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

    /*----------设置卡片们，最多八个------------*/
    card1 = new QWidget;
    card2 = new QWidget;
    card3 = new QWidget;
    card4 = new QWidget;
    card5 = new QWidget;
    card6 = new QWidget;
    card7 = new QWidget;
    card8 = new QWidget;
    widgetList << card1 << card2 << card3 << card4 <<
                  card5 << card6 << card7 << card8;

    count1 = new SampleCount;
    count2 = new SampleCount;
    count3 = new SampleCount;
    count4 = new SampleCount;
    count5 = new SampleCount;
    count6 = new SampleCount;
    count7 = new SampleCount;
    count8 = new SampleCount;
    countList << count1 << count2 <<count3 << count4 <<
                 count5 << count6 << count7 << count8;


    circleList << "D:\\Code\\QT\\VoicePrint2\\image\\icon\\circle_pink.png"
               << "D:\\Code\\QT\\VoicePrint2\\image\\icon\\circle_green.png"
               << "D:\\Code\\QT\\VoicePrint2\\image\\icon\\circle_orange.png"
               << "D:\\Code\\QT\\VoicePrint2\\image\\icon\\circle_blue.png";
    colorList << "#f88397" << "#31cdcc" << "#fda15e" << "829de0";



    cardLayout = new QGridLayout;
    ui->widgetContents->setLayout(cardLayout);

    /*---------设置滚动条样式----------*/
    ui->scrollArea->setStyleSheet("QScrollArea {background-color:transparent;}");
    ui->scrollArea->viewport()->setStyleSheet("background-color:transparent;");
    setStyleSheet("QScrollArea{"
                  "border: none;"
                  "}"
                  "QScrollBar:vertical{"
                  "background: white;"
                  "padding-left:6px;"
                  "padding-right:0px;"
                  "border: none;"
                  "}"
                  "QScrollBar::handle{"
                  "background: #cadce7;"
                  "border-radius: 6px;"
                  "min-height: 50px;"
                  "}"
                  "QScrollBar::handle:hover{"
                  "background: #4ea0ea;"
                  "}"
                  "QScrollBar::add-line{"
                  "border: none;"
                  "}"
                  "QScrollBar::sub-line{"
                  "border: none;"
                  "}"
                  "QScrollBar::sub-page{"
                  "background: white;"
                  "}"
                  "QScrollBar::add-page{"
                  "background: white;"
                  "}");
    //    ui->scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);


    ui->cardLayout->setContentsMargins(0,10,0,10);
    cardLayout->setContentsMargins(10,10,0,10);
    cardLayout->setHorizontalSpacing(15);
    cardLayout->setVerticalSpacing(30);

    /*-------------设置图片--------------*/
    imageURL = "../VoicePrint/image/icon/wind_turbine.png";
    ui->pic->setPixmap(QPixmap(imageURL));
    ui->pic->setScaledContents(true);
    ui->pic->setMinimumSize(350, 620);
}


void PageHome::countBox(QString title="风机叶片")
{
    titleList << title;
    /*--------查询数据库---------*/
    query.exec(QString("SELECT isNormal FROM form WHERE categorySub=='%1'").arg(title));
    int cateCount=0, normalCount=0;
    while(query.next()) cateCount++;
    query.exec(QString("SELECT isNormal FROM form WHERE categorySub=='%1' AND isNormal='正常'").arg(title));
    while(query.next()) normalCount++;
    //    qDebug()<<QString("在种类：%1中，一共有%2条记录，其中正常为%3个").arg(title).arg(cateCount).arg(normalCount);

    /*--------设置小卡片样式------*/
    QWidget *testWidget = widgetList[count];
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
    /*小卡片内容*/
//    SampleCount *blade = new SampleCount;
    countList[count]->setAttribute(circleList[count%4], title, colorList[count%4], cateCount, normalCount, logoList[title]);
    cardLayout->addWidget(testWidget, count/2, count%2, 1, 1, Qt::AlignLeft|Qt::AlignTop);  // 设置文字描述框占比
    QHBoxLayout *mini_layout = new QHBoxLayout(testWidget);
    mini_layout->addWidget(countList[count], Qt::AlignLeft);
    mini_layout->setMargin(0);
    count++;
}

void PageHome::resizeEvent(QResizeEvent *)
{
    int textWid = this->width() * 0.65;
    int cardWid = (textWid / 2 - 22)*0.99;
    int cardHeight = (cardWid * 130 /360)*0.99;
    for (int i=0; i<count; i++) {
        widgetList[i]->setFixedSize(cardWid,cardHeight);
    }
    ui->textCard->setFixedWidth(textWid-3);
    ui->scrollArea->setFixedSize(textWid, textWid*305/770);
    //    qDebug()<<textWid;
}

PageHome::~PageHome()
{
    delete ui;
}

void PageHome::updateDatabase()
{
    for (int i=0; i<count; i++) {
        QString title = titleList[i];
        int cateCount=0, normalCount=0;
        query.exec(QString("SELECT isNormal FROM form WHERE categorySub=='%1'").arg(title));
        while(query.next()) cateCount++;
        query.exec(QString("SELECT isNormal FROM form WHERE categorySub=='%1' AND isNormal='正常'").arg(title));
        while(query.next()) normalCount++;
        countList[i]->setAttribute(circleList[i%4], title, colorList[i%4], cateCount, normalCount, logoList[title]);
    }

}
