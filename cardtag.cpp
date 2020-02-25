#include "cardtag.h"

CardTag::CardTag(QWidget *parent) : QWidget(parent)
{
    /*------------------------初始化-----------------*/
    title = "这里是标题哦！";

    /*----------------定义字体-------------------*/
    QFont logoFont;
    int logoFontId = QFontDatabase::addApplicationFont("../VoicePrint/image/font/fonts/icomoon.ttf");
    QString logoFontName = QFontDatabase::applicationFontFamilies(logoFontId).at(0);
    logoFont = QFont(logoFontName);
    logoFont.setPixelSize(22);


    /*-----------------圆角阴影--------------------*/
    testWidget = new QWidget(this);
//    this->setContentsMargins(0,0,20,20);
    testWidget->setGeometry(10,10,0,0);  //框框往右下边挪一点点，给左上阴影预留位置
    testWidget->setObjectName("testWidget");
//    testWidget->setProperty("class", "border_radius");
    testWidget->setStyleSheet("#testWidget{"
                        "background-color: white;"
                        "border-radius: 10px;"
                        "}");
    QGraphicsDropShadowEffect *Shadow = new QGraphicsDropShadowEffect(this);
    Shadow->setColor(QColor("#CCCCCC"));
    Shadow->setBlurRadius(15);
    Shadow->setOffset(0, 0);
    testWidget->setGraphicsEffect(Shadow);
    testWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    /*---------------------文字描述-----------------*/
    QGridLayout *mini_layout = new QGridLayout(testWidget);
    p_titleLogo = new QLabel;
    p_titleLogo->setFont(logoFont);
    p_titleLogo->setText(QChar(0xe90b));
    p_titleLogo->setStyleSheet("color: #3890e7");
    mini_layout->addWidget(p_titleLogo, 0, 0, Qt::AlignLeft|Qt::AlignTop);
    p_titleBar = new QLabel;
    p_titleBar->setFont(QFont("微软雅黑", 10));
    p_titleBar->setText(title);
    mini_layout->addWidget(p_titleBar, 0 ,1, Qt::AlignLeft|Qt::AlignTop);  //文字描述里内容的对齐方式
    mini_layout->setMargin(20); // 文字描述里内容之间的 空隙
    mini_layout->setSpacing(10);
    mini_layout->setAlignment(Qt::AlignLeft);

}

void CardTag::setTitle(const QString &text)
{
    title = text;
    p_titleBar->setText(title);
}

void CardTag::setMiniSize(const int &width, const int &height)
{
//    testWidget->setMinimumSize(width, height);
    testWidget->setFixedSize(width, height);
//    qDebug() << "宽：" <<this->size().width();
//    qDebug() << "高：" <<this->size().height();
    testWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void CardTag::resizeEvent(QResizeEvent *)
{
    currentWidth = this->width();
    currentHeight = this->height();
    emit currentSize(currentWidth, currentHeight);
    testWidget->setFixedSize(this->width()-20, this->height()-20);
//    testWidget->setFixedSize(this->width(), this->height());
}

void CardTag::isTitleBarVisible(bool visible)
{
    if (visible==false) {
        p_titleBar->hide();
        p_titleLogo->hide();
    }
}
