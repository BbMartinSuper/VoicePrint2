#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    ui->center->setStyleSheet("#center{background-color: white;}");

    QGraphicsDropShadowEffect *Shadow = new QGraphicsDropShadowEffect(this);
    Shadow->setColor(QColor("#000000"));
    Shadow->setBlurRadius(20);
    Shadow->setOffset(10, 10);
    this->setGraphicsEffect(Shadow);




    /*------------------------标题栏titleBar----------------------*/

    ui->titleBarLayout->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    /**设置标题栏颜色**/
    ui->titleBar->setStyleSheet("#titleBar{background-color: #4ea0ea}");  //4ea0ea

    /**设置字体**/
    logoFontId = QFontDatabase::addApplicationFont("../VoicePrint/image/font/fonts/icomoon.ttf");
    QFont logoFont = QFont(QFontDatabase::applicationFontFamilies(logoFontId).at(0));
    logoFont.setPointSize(15);

    /**设置标题LOGO**/
    ui->titleLogo->setText(QChar(0xe904));
    ui->titleLogo->setFont(logoFont);
    ui->titleLogo->setFixedSize(30,30);
    ui->titleLogo->setStyleSheet("color: white");

    /**设置标题字体**/
    ui->titleText->setStyleSheet("color: white");

    /**设置按钮**/
    ui->minimize->setText(QChar(0xe902));
    ui->minimize->setFont(logoFont);
    ui->minimize->setFixedSize(30, 30);
    ui->minimize->setStyleSheet("QPushButton{"
                                "font: 18px;"
                                "border-style: none;"
                                "color: white;"
                                "}"
                                "QPushButton:hover{"
                                "color: #011324;"
                                "}");

    ui->maximize->setFixedSize(30, 30);
    ui->maximize->setText(QChar(0xe903));
    ui->maximize->setFont(logoFont);
    ui->maximize->setStyleSheet("QPushButton{"
                                "font: 18px;"
                                "border-style: none;"
                                "color: white;"
                                "}"
                                "QPushButton:hover{"
                                "color: #011324;"
                                "}");

    ui->close->setFixedSize(30, 30);
    ui->close->setText(QChar(0xe907));
    ui->close->setFont(logoFont);
    ui->close->setStyleSheet("QPushButton{"
                             "font: 18px;"
                             "border-style: none;"
                             "color: white;"
                             "}"
                             "QPushButton:hover{"
                             "background-color: #eb4f4f;"
                             "}");

    connect(ui->minimize, SIGNAL(clicked(bool)), this, SLOT(onClicked()));
    connect(ui->maximize, SIGNAL(clicked(bool)), this, SLOT(onClicked()));
    connect(ui->close, SIGNAL(clicked(bool)), this, SLOT(onClicked()));


    /*------------------------底栏bottomBar----------------------*/

    ui->bottomBarLayout->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    /**设置底栏颜色**/
    ui->bottomBar->setStyleSheet("#bottomBar{background-color: #4ea0ea}");

    /**设置底框LOGO**/
    QPixmap labLogo = QPixmap("../VoicePrint/image/icon/lab.png");
    ui->labLogo->setPixmap(labLogo);
    ui->labLogo->setFixedSize(40,40);
    ui->labLogo->setScaledContents(true);

    /**设置字体颜色**/
    ui->labText->setStyleSheet("color: white");


    /*---------------------------导航栏nav-----------------------*/
    nav = new NavigationBar;
    nav->addItem({"风力发电", "风机叶片", "变桨系统", "偏航系统", "主齿轮箱"});
    nav->addItem({"军事领域", "直升机旋翼", "潜艇螺旋桨", "UUV"});
    nav->addItem({"工业加工", "金刚石顶锤", "机床"});
    nav->addItem({"交通运输", "火车滚动轴承", "高电受电弓", "火车通过"});
    nav->addItem({"自然界动物", "羊", "鸟", "狗", "鲸鱼"});
    nav->addItem({"人", "婴儿", "老人", "感冒", "敲击"});
    nav->addItem({"自然环境", "风", "雷电", "下雨"});
    ui->centerLayout->setAlignment(Qt::AlignLeft);
    //    ui->centerLayout->addWidget(nav,  Qt::AlignLeft);
    ui->scrollArea->setWidget(nav);
    setStyleSheet("QScrollArea{"
                  "border: none;"
                  "}"
                  "QScrollBar:vertical{"
                  "background: #f0f0f0;"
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
                  "background: #f0f0f0;"
                  "}"
                  "QScrollBar::add-page{"
                  "background: #f0f0f0;"
                  "}");
    ui->scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);


    /*-----------载入数据库----------*/
    //    sql tempSql;
    QString path = "D:/Code/QT/VoicePrint2/data";
    tempSql.getFileName(path);
    /*---------------------------实现导航栏切换功能------------------------------*/

    ui->center->setMinimumSize(1366, 648);
    ui->center->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);



    /*新建【风电机组】页面*/
    homeWT = new PageHome;
    homeWT->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    ui->centerRightLayout->addWidget(homeWT,  Qt::AlignLeft);
    homeWT->countBox(tempSql.query,
                     "../VoicePrint/image/icon/png_blade.png",
                     "风机叶片",
                     "#F88397");
    homeWT->countBox(tempSql.query,
                     "../VoicePrint/image/icon/png_var_pitch.png",
                     "变桨系统",
                     "#F88397");
    homeWT->countBox(tempSql.query,
                     "../VoicePrint/image/icon/png_yaw.png",
                     "偏航系统",
                     "#F88397");
    homeWT->countBox(tempSql.query,
                     "../VoicePrint/image/icon/png_gear.png",
                     "主齿轮箱",
                     "#F88397");


    /*新建【风机叶片】页面*/
    bladePage = new PageTwo;
    addCategorySub(bladePage, "风机叶片", "D:\\Code\\QT\\VoicePrint\\image\\icon\\intro_blade.png");

    /*新建【变桨系统】页面*/
    PageTwo *varPitchPage = new PageTwo;
    addCategorySub(varPitchPage, "变桨系统", "D:\\Code\\QT\\VoicePrint\\image\\icon\\intro_blade.png");

    /*新建【偏航系统】页面*/
    PageTwo *yawSystemPage = new PageTwo;
    addCategorySub(yawSystemPage, "偏航系统", "D:\\Code\\QT\\VoicePrint\\image\\icon\\intro_blade.png");

    /*新建【主齿轮箱】页面*/
    PageTwo *gear = new PageTwo;
    addCategorySub(gear, "主齿轮箱", "D:\\Code\\QT\\VoicePrint\\image\\icon\\intro_blade.png");

    /*新建【直升机旋翼】页面*/
    PageTwo *helicoper = new PageTwo;
    addCategorySub(helicoper, "直升机旋翼", "D:\\Code\\QT\\VoicePrint\\image\\icon\\intro_blade.png");


    /*------切换菜单栏--------*/
    connect(nav, &NavigationBar::currentItemChanged, this, [=](QString &item){
        qDebug() << item;
        if (item=="风力发电") {
            switchCategoryPri(homeWT);
        }
        else if (item=="风机叶片") {
            homeWT->hide();
            switchCategorySub(bladePage);
        }
        else if (item=="变桨系统") {
            homeWT->hide();
            switchCategorySub(varPitchPage);
        }
        else if (item=="偏航系统") {
            homeWT->hide();
            switchCategorySub(yawSystemPage);
        }
        else if (item=="主齿轮箱") {
            homeWT->hide();
            switchCategorySub(gear);
        }
        else if (item=="直升机旋翼") {
            homeWT->hide();
            switchCategorySub(helicoper);
        }

    });
    ui->centerRightLayout->setAlignment(Qt::AlignLeft);
}


void MainWindow::resizeEvent(QResizeEvent *)
{
    int scrollWid = width()*0.148;
    int navWid = scrollWid-10;
    nav->setWidth(navWid);
    ui->scrollArea->setFixedWidth(scrollWid);

}

void MainWindow::mouseDoubleClickEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && event->y()<ui->titleBar->height())
    {
        if(windowState() != Qt::WindowFullScreen)
        {
            setWindowState(Qt::WindowFullScreen);
        }
        else setWindowState(Qt::WindowNoState);
    }
    event->ignore();
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && event->y()<ui->titleBar->height())
    {
        mouse_press = true;
        pos = event->globalPos();
    }
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    mouse_press = false;
    event->ignore();

}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (mouse_press)
    {
        QPoint move_pos = event->globalPos() - pos;
        // 移动窗体
        window()->move(window()->pos() + move_pos);
        pos = event->globalPos();
    }
    event->ignore();
}

void MainWindow::onClicked()
{
    QPushButton *pButton = qobject_cast<QPushButton*>(sender());
    QWidget *pWindow = this->window();

    if (pWindow->isTopLevel())
    {
        if(pButton == ui->minimize)
        {
            pWindow->showMinimized();
        }
        else if (pButton == ui->maximize)
        {
            if (isWinMax==false)
            {
                pWindow->showMaximized();
                isWinMax = true;
            }
            else
            {
                pWindow->showNormal();
                isWinMax = false;
            }
        }
        else if (pButton == ui->close)
        {
            pWindow->close();
        }
    }
}

void MainWindow::addCategorySub(PageTwo *page, const QString name, const QString imageURL)
{
    page->showDBS(tempSql.tempDb, name);
    page->showPixmap(imageURL);
    page->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    ui->centerRightLayout->addWidget(page,  Qt::AlignLeft);
    ui->centerRightLayout->setSpacing(0);
    page->hide();
    categorySubList.append(page);
}

void MainWindow::switchCategorySub(PageTwo *page)
{
    page->show();
    for (int i=0; i<categorySubList.size(); i++)
    {
        if (categorySubList[i]==page) continue;
        categorySubList[i]->hide();
        categorySubList[i]->resetPlayer();
    }
    ui->centerRightLayout->setSpacing(0);

}

void MainWindow::switchCategoryPri(PageHome *page)
{
    page->show();
    for (int i=0; i<categorySubList.size(); i++)
    {
        categorySubList[i]->hide();
        categorySubList[i]->resetPlayer();
    }
    ui->centerRightLayout->setSpacing(20);

}

MainWindow::~MainWindow()
{
    delete ui;
}
