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
    nav->addItem({"人", "生病", "年龄", "情绪", "行为"});
    nav->addItem({"自然环境", "风", "雷电", "下雨"});

    logoList["风机叶片"] = 0xe908;
    logoList["变桨系统"] = 0xe901;
    logoList["偏航系统"] = 0xe90a;
    logoList["主齿轮箱"] = 0xe906;
    logoList["直升机旋翼"] = 0xe922;
    logoList["潜艇螺旋桨"] = 0xe914;
    logoList["UUV"] = 0xe913;
    logoList["金刚石顶锤"] = 0xe915;
    logoList["机床"] = 0xe918;
    logoList["火车滚动轴承"] = 0xe91a;
    logoList["高电受电弓"] = 0xe921;
    logoList["火车通过"] = 0xe910;
    logoList["羊"] = 0xe911;
    logoList["鸟"] = 0xe927;
    logoList["狗"] = 0xe919;
    logoList["鲸鱼"] = 0xe923;
    logoList["生病"] = 0xe912;
    logoList["年龄"] = 0xe91d;
    logoList["情绪"] = 0xe91c;
    logoList["行为"] = 0xe91b;
    logoList["风"] = 0xe917;
    logoList["雷电"] = 0xe91f;
    logoList["下雨"] = 0xe924;

    nav->logoList = logoList;

    ui->centerLayout->setAlignment(Qt::AlignLeft);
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
    PageHome *homeWT = new PageHome;
    addCategoryPri(homeWT, {"风机叶片", "变桨系统", "偏航系统", "主齿轮箱"});
    homeWT->show();

    /*新建【军事领域】页面*/
    PageHome *homeArmy = new PageHome;
    addCategoryPri(homeArmy, {"直升机旋翼", "潜艇螺旋桨", "UUV"});

    /*新建【工业加工】页面*/
    PageHome *homeIndu = new PageHome;
    addCategoryPri(homeIndu, {"金刚石顶锤", "机床"});

    /*新建【交通运输】页面*/
    PageHome *homeTransport = new PageHome;
    addCategoryPri(homeTransport, {"火车滚动轴承", "高电受电弓", "火车通过"});

    /*新建【自然界动物】页面*/
    PageHome *homeAnimals = new PageHome;
    addCategoryPri(homeAnimals, {"羊", "鸟", "狗", "鲸鱼"});

    /*新建【人】页面*/
    PageHome *homeHuman = new PageHome;
    addCategoryPri(homeHuman, {"生病", "年龄", "情绪", "行为"});

    /*新建【自然环境】页面*/
    PageHome *homeClimate = new PageHome;
    addCategoryPri(homeClimate, {"风", "雷电", "下雨"});



    /*新建【风机叶片】页面*/
    bladePage = new PageTwo;
    addCategorySub(bladePage, "风机叶片", "D:\\Code\\QT\\VoicePrint\\image\\icon\\intro_blade.png");

    /*新建【变桨系统】页面*/
    PageTwo *varPitchPage = new PageTwo;
    addCategorySub(varPitchPage, "变桨系统", "");

    /*新建【偏航系统】页面*/
    PageTwo *yawSystemPage = new PageTwo;
    addCategorySub(yawSystemPage, "偏航系统", "");

    /*新建【主齿轮箱】页面*/
    PageTwo *gearPage = new PageTwo;
    addCategorySub(gearPage, "主齿轮箱", "");

    /*新建【直升机旋翼】页面*/
    PageTwo *helicoperPage = new PageTwo;
    addCategorySub(helicoperPage, "直升机旋翼", "");


    /*新建【潜艇螺旋桨】页面*/
    PageTwo *submarinePage = new PageTwo;
    addCategorySub(submarinePage, "潜艇螺旋桨", "");


    /*新建【UUV】页面*/
    PageTwo *UUVPage = new PageTwo;
    addCategorySub(UUVPage, "UUV", "");


    /*新建【金刚石顶锤】页面*/
    PageTwo *hammerPage = new PageTwo;
    addCategorySub(hammerPage, "金刚石顶锤", "");


    /*新建【机床】页面*/
    PageTwo *toolPage = new PageTwo;
    addCategorySub(toolPage, "机床", "");


    /*新建【火车滚动轴承】页面*/
    PageTwo *bearingPage = new PageTwo;
    addCategorySub(bearingPage, "火车滚动轴承", "");


    /*新建【高电受电弓】页面*/
    PageTwo *highVoltagePage = new PageTwo;
    addCategorySub(highVoltagePage, "高电受电弓", "");


    /*新建【火车通过】页面*/
    PageTwo *trainPassPage = new PageTwo;
    addCategorySub(trainPassPage, "火车通过", "");


    /*新建【羊】页面*/
    PageTwo *sheepPage = new PageTwo;
    addCategorySub(sheepPage, "羊", "");


    /*新建【鸟】页面*/
    PageTwo *birdPage = new PageTwo;
    addCategorySub(birdPage, "鸟", "");


    /*新建【狗】页面*/
    PageTwo *dogPage = new PageTwo;
    addCategorySub(dogPage, "狗", "");

    /*新建【鲸鱼】页面*/
    PageTwo *whalePage = new PageTwo;
    addCategorySub(whalePage, "鲸鱼", "");


    /*新建【生病】页面*/
    PageTwo *illPage = new PageTwo;
    addCategorySub(illPage, "生病", "");


    /*新建【年龄】页面*/
    PageTwo *agePage = new PageTwo;
    addCategorySub(agePage, "年龄", "");


    /*新建【情绪】页面*/
    PageTwo *emotionPage = new PageTwo;
    addCategorySub(emotionPage, "情绪", "");


    /*新建【行为】页面*/
    PageTwo *actionPage = new PageTwo;
    addCategorySub(actionPage, "行为", "");


    /*新建【风】页面*/
    PageTwo *windPage = new PageTwo;
    addCategorySub(windPage, "风", "");


    /*新建【雷电】页面*/
    PageTwo *lightningPage = new PageTwo;
    addCategorySub(lightningPage, "雷电", "");


    /*新建【下雨】页面*/
    PageTwo *rainPage = new PageTwo;
    addCategorySub(rainPage, "下雨", "");


    /*------切换菜单栏--------*/
    connect(nav, &NavigationBar::currentItemChanged, this, [=](QString &item){
        qDebug() << item;
        if (item=="风力发电") {
            switchCategoryPri(homeWT);
        }
        else if (item=="军事领域") {
            homeWT->hide();
            switchCategoryPri(homeArmy);
        }
        else if (item=="工业加工") {
            homeWT->hide();
            switchCategoryPri(homeIndu);
        }
        else if (item=="交通运输") {
            homeWT->hide();
            switchCategoryPri(homeTransport);
        }
        else if (item=="自然界动物") {
            homeWT->hide();
            switchCategoryPri(homeAnimals);
        }
        else if (item=="人") {
            homeWT->hide();
            switchCategoryPri(homeHuman);
        }
        else if (item=="自然环境") {
            homeWT->hide();
            switchCategoryPri(homeClimate);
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
            switchCategorySub(gearPage);
        }
        else if (item=="直升机旋翼") {
            homeWT->hide();
            switchCategorySub(helicoperPage);
        }
        else if (item=="潜艇螺旋桨") {
            homeWT->hide();
            switchCategorySub(submarinePage);
        }
        else if (item=="UUV") {
            homeWT->hide();
            switchCategorySub(UUVPage);
        }
        else if (item=="金刚石顶锤") {
            homeWT->hide();
            switchCategorySub(hammerPage);
        }
        else if (item=="机床") {
            homeWT->hide();
            switchCategorySub(toolPage);
        }
        else if (item=="火车滚动轴承") {
            homeWT->hide();
            switchCategorySub(bearingPage);
        }
        else if (item=="高电受电弓") {
            homeWT->hide();
            switchCategorySub(highVoltagePage);
        }
        else if (item=="火车通过") {
            homeWT->hide();
            switchCategorySub(trainPassPage);
        }
        else if (item=="羊") {
            homeWT->hide();
            switchCategorySub(sheepPage);
        }
        else if (item=="鸟") {
            homeWT->hide();
            switchCategorySub(birdPage);
        }
        else if (item=="狗") {
            homeWT->hide();
            switchCategorySub(dogPage);
        }
        else if (item=="鲸鱼") {
            homeWT->hide();
            switchCategorySub(whalePage);
        }
        else if (item=="生病") {
            homeWT->hide();
            switchCategorySub(illPage);
        }
        else if (item=="年龄") {
            homeWT->hide();
            switchCategorySub(agePage);
        }
        else if (item=="情绪") {
            homeWT->hide();
            switchCategorySub(emotionPage);
        }
        else if (item=="行为") {
            homeWT->hide();
            switchCategorySub(actionPage);
        }
        else if (item=="风") {
            homeWT->hide();
            switchCategorySub(windPage);
        }
        else if (item=="雷电") {
            homeWT->hide();
            switchCategorySub(lightningPage);
        }
        else if (item=="下雨") {
            homeWT->hide();
            switchCategorySub(rainPage);
        }

    });
    ui->centerRightLayout->setAlignment(Qt::AlignLeft);
}


void MainWindow::resizeEvent(QResizeEvent *)
{
    int scrollWid = width()*0.16;  //0.148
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

void MainWindow::addCategoryPri(PageHome *page,
                                const QList<QString> subList,
                                const QString imageURL)
{

    page->logoList = logoList;
    page->query = tempSql.query;
    page->imageURL = imageURL;
    for (int i=0; i<subList.size(); i++) {
        page->countBox(subList[i]);
    }
    page->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    ui->centerRightLayout->addWidget(page,  Qt::AlignLeft);
    categoryPriList.append(page);
    page->hide();

}

void MainWindow::switchCategorySub(PageTwo *page)
{
    page->show();
    for (int i=0; i<categoryPriList.size(); i++) {
        categoryPriList[i]->hide();
    }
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
    for (int i=0; i<categoryPriList.size(); i++)
    {
        if (categoryPriList[i]==page) continue;
        categoryPriList[i]->hide();
    }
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
