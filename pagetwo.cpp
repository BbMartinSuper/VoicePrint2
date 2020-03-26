#include "pagetwo.h"
#include "ui_pagetwo.h"

QT_CHARTS_USE_NAMESPACE

static QString formatTime(qint64 timeMilliSeconds)
{
    qint64 seconds = timeMilliSeconds / 1000;
    const qint64 minutes = seconds / 60;
    seconds -= minutes * 60;
    return QStringLiteral("%1:%2")
            .arg(minutes, 2, 10, QLatin1Char('0'))
            .arg(seconds, 2, 10, QLatin1Char('0'));
}

PageTwo::PageTwo(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PageTwo)
{
    ui->setupUi(this);
    setAcceptDrops(true);

    /*读个文件*/
    //    voiceUrl = "D:\\2019年12月8日\\A02-20000227110540.wav";
    voiceUrl = "";;
    QList<qint16> initdata;  // 声音波形文件
    //    ReadWav(voiceUrl, initdata);

    /*初始化字体文件*/
    int logoFontId = QFontDatabase::addApplicationFont("..\\VPsystem\\resource\\font\\icomoon.ttf");
    QString logoFontName = QFontDatabase::applicationFontFamilies(logoFontId).at(0);
    logoIconFont = QFont(logoFontName);
    logoIconFont.setPixelSize(30);


    /*------------------------------时频图--------------------------------*/
    ui->cardTimeFre->setTitle("时频图像");
    ui->cardTimeFre->setMiniSize(270-5, 245-20);

    /*初始化汉明窗*/
    for (int i = 0; i < nfft_; ++i) {
        double a = 0.46;
        double temp = (1-a) - a*cos(2*3.1415926*i/(nfft_-1));
        hanmming.insert(i, temp);
    }

    drawSpecgram(image, initdata);
    specgram = new QLabel;
    pixmap=new QPixmap();
    pixmap->convertFromImage(image);
    ui->cardTimeFreLayout->addWidget(specgram);
    ui->cardTimeFreLayout->setAlignment(Qt::AlignCenter);
    specgram->setPixmap(*pixmap);
    specgram->setFixedSize(200,150);
    specgram->setScaledContents(true);
    specgram->setContentsMargins(50, 50, 10, 30);
    /*安装事件过滤器*/
    specgram->installEventFilter(this);
    //        specgram->setStyleSheet("background-color: rgba(255,0,0,25);"); // 滚动条Widget所在位置test
    /*画滑动播放条*/
    QHBoxLayout *timeScrollLayout = new QHBoxLayout(specgram);
    timeScroll = new QWidget();
    timeScrollLayout->setContentsMargins(0,0,0,0);
    timeScrollLayout->addWidget(timeScroll);
    timeScroll->installEventFilter(this);
    //    timeScroll->setStyleSheet("background-color: rgba(255,0,0,130)");


    /**********----------------------时域波形-----------------------**********/

    ui->cardTime->setTitle("时域波形");
    ui->cardTime->setMiniSize(555-5, 250-22); // 初始化大小

    series = new QLineSeries();
    series->setUseOpenGL(true);  // 开了OpenGL就不卡啦！
    for (int i=0; i<initdata.size(); i++)
    {
        *series << QPointF(i, initdata[i]);
    }
    //    series->setPen(QPen(QColor("rgba(78, 160, 234, 100)"), 2));
    //    series->setColor(QColor(qRgba(78, 160, 234, 0.5)));  // #009519 #4ea0ea rgba(78,160,234,100)
    chart = new QChart();
    chart->legend()->hide();
    chart->setBackgroundVisible(false);
    chart->addSeries(series);

    /*设置Y坐标*/
    QValueAxis *timeAxisY = new QValueAxis;
    timeAxisY->setRange(-1, 1);
    timeAxisY->setLabelFormat("%.1f");
    timeAxisY->setLabelsFont(QFont("黑体", 7));
    timeAxisY->setTickCount(3);
    timeAxisY->setMinorTickCount(1);
    chart->addAxis(timeAxisY, Qt::AlignLeft);

    /*设置X坐标*/
    QValueAxis *timeAxisX = new QValueAxis;
    //    timeAxisX->setRange(0,11);
    timeAxisX->setLabelFormat("%u");
    timeAxisX->setTickCount(12);
    timeAxisX->setLabelsFont(QFont("黑体", 7));
    //        timeAxisX->setMinorTickCount(2);
    timeAxisX->setGridLineVisible(false);
    chart->addAxis(timeAxisX, Qt::AlignBottom);


    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    ui->cardTimeLayout->addWidget(chartView, Qt::AlignBottom);
    ui->cardTimeLayout->setContentsMargins(0, 50, 0, 0);
    ui->cardTime->setStyleSheet("background-color: rgba(255,255,255,0)"); // 将丑陋的背景灰色去掉

    QHBoxLayout *timeScrollLayout2 = new QHBoxLayout(chartView);
    timeScroll2 = new QWidget();
    timeScrollLayout2->addWidget(timeScroll2);
    timeScroll2->installEventFilter(this);
    timeScroll2->raise();





    /**********----------------------图片-----------------------**********/

    ui->cardPic->setTitle("部件展示");
    ui->cardPic->setMiniSize(540-5, 210-15);
    picture = new QLabel();
    //    picture->setPixmap(QPixmap("D:\\Code\\QT\\VoicePrint\\image\\icon\\intro_blade.png"));
    picture->setFixedSize(530, 200);
    picture->setScaledContents(true);
    ui->cardPicLayout->addWidget(picture);
    ui->cardPic->setStyleSheet("background-color: rgba(255,255,255,0)");
    //    showPixmap("D:\\Code\\QT\\VoicePrint\\image\\icon\\intro_blade.png");

    /*--------------------------------------------------------------------*/

    ui->cardList->setTitle("音频列表");
    ui->cardList->setMiniSize(540-5, 290-25);
    ui->updateButton->setFixedSize(30,30);
    /*刷新当前页面的播放列表，并发出信号让其他页面一起刷新*/
    connect(ui->updateButton, &QPushButton::clicked, this, [=]{
        updateDatabase();
        emit clickedRefreshButton();
    });
    ui->updateButton->setFont(QFont(logoFontName, 12));
    ui->updateButton->setText(QChar(0xe92c));
    ui->updateButton->setStyleSheet("#updateButton{"
                                    "background: transparent;"
                                    "color: #4ea0ea;"
                                    "border: 0, solid;"
                                    "}"
                                    "#updateButton:hover{"
                                    "color: #eb4f50;"
                                    "}");


    /******---------------------------播放器-------------------------------*****/

    /*初始化要播放的音乐*/
    mplayer = new QMediaPlayer(this);
    //    mplayer->setMedia(QUrl::fromLocalFile("D:\\Code\\QT\\VoicePrint\\image\\music\\test.wav"));
    //    mplayer->setMedia(QUrl::fromLocalFile(voiceUrl));
    //    mplayer->setVolume(100);
    mplayer->setNotifyInterval(50);
    timeAxisX->setRange(0, 1);

    /*初始化QSS样式*/
    ui->playerSlider->setStyleSheet("#playerSlider::groove{"
                                    "height: 3px;"
                                    "background: transparant;"
                                    "}"
                                    "#playerSlider::sub-page{"
                                    "height: 3px;"
                                    "background: qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:0, stop:0 #71ff96, stop:0.5 #4eeae8, stop:1 #4ea0ea);"
                                    //                                    "background: qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:0, stop:0 #ff35f3, stop:0.5 #71ff96, stop:1 #4ea0ea);"
                                    "}"
                                    "#playerSlider::add-page{"
                                    "height: 2px;"
                                    "background: #f1eff0;"
                                    "}"
                                    "#playerSlider::handle{"
                                    "width: 10px;"
                                    "height: 8px;"
                                    "background: #54a2ea;"
                                    //                                    "margin: -6px 0px -6px 0px;"
                                    "border-radius: 4px;"
                                    "margin: -4px, -4px, -6px, -6px;"
                                    "}");

    ui->player->installEventFilter(this); // 安装事件过滤器，用子控件绘图事件绘制播放器的背景色
    ui->btnPlay->setFixedSize(60,60);
    ui->btnPlay->setStyleSheet("#btnPlay{"
                               "background-color: #4ea0ea;"
                               "border: 0, solid;"
                               "border-radius: 30px;"
                               "color: white;"
                               "}");
    ui->btnPlay->setFont(logoIconFont);  //初始化设定播放键
    ui->btnPlay->setText(QChar(0xe90d));  // 暂停状态，播放键

    ui->btnNext->setStyleSheet("#btnNext{"
                               "background: transparent;"
                               "border: 0, solid;"
                               "}"
                               "#btnNext:hover{"
                               "color: #4ea0ea;"
                               "}");
    logoIconFont.setPixelSize(32);
    ui->btnNext->setFont(logoIconFont);
    ui->btnNext->setText(QChar(0xe909));
    ui->btnPrev->setStyleSheet("#btnPrev{"
                               "background:transparent;"
                               "border: 0, solid;"
                               "}"
                               "#btnPrev:hover{"
                               "color: #4ea0ea;"
                               "}");
    ui->btnPrev->setFont(logoIconFont);
    ui->btnPrev->setText(QChar(0xe905));

    logoIconFont.setPixelSize(30);
    ui->btnVolume->setStyleSheet("#btnVolume{"
                                 "background: transparent;"
                                 "border: 0, solid;"
                                 "color: #525356;"
                                 "}"
                                 "#btnVolume:hover{"
                                 "color:#4ea0ea;"
                                 "}");
    ui->btnVolume->setFont(logoIconFont);
    ui->btnVolume->setText(QChar(0xe900));
    connect(ui->btnVolume, &VolumeButton::volumeChanged, mplayer, &QMediaPlayer::setVolume);

    ui->currentTime->setText("00:00");
    ui->currentTime->setStyleSheet("color: #525356;");
    ui->mark->setStyleSheet("color: #525356");
    ui->allTime->setText("00:00");
    ui->allTime->setStyleSheet("color: #525356;");

    ui->musicLogo->setFixedSize(55, 55);
    ui->musicLogo->setStyleSheet("background: #eb4f50;"
                                 "border-radius: 10px;"
                                 "color: white;");
    ui->musicLogo->setFont(QFont(logoFontName, 25));
    ui->musicLogo->setText(QChar(0xe90e));
    ui->musicName->setFont(QFont("微软雅黑", 13));
    ui->musicName->setText("请选择文件");
    ui->windFarm->setFont(QFont("微软雅黑", 9));
    ui->windFarm->setText("请选择文件");
    ui->date->setFont(QFont("微软雅黑", 9));
    ui->date->setText("请选择文件");
    ui->musicInfo->setStyleSheet("color: #525356;");

    /*--------下一首事件---------*/
    connect(ui->btnNext, &QPushButton::clicked, this, [=]{
        if (currentViewRowIndex<model->rowCount()-1)
        {
            QString URL = model->data(model->index(currentViewRowIndex+1, 6)).toString();
            mplayer->setMedia(QUrl::fromLocalFile(URL));
            QItemSelectionModel *selectionModel = view->selectionModel();
            selectionModel->select(QItemSelection(view->model()->index(currentViewRowIndex, 0, QModelIndex()),
                                                  view->model()->index(currentViewRowIndex, 5, QModelIndex())),
                                   QItemSelectionModel::Clear); // 清除当前选中行
            selectionModel->select(QItemSelection(view->model()->index(currentViewRowIndex+1, 0, QModelIndex()),
                                                  view->model()->index(currentViewRowIndex+1, 5, QModelIndex())),
                                   QItemSelectionModel::Select); // 选中下一行（效果）
            view->selectionModel()->setCurrentIndex(model->index(currentViewRowIndex+1, 0), QItemSelectionModel::Select);// 选中下一行（内容：可以触发选中信号）
        }
    });

    /*--------上一首事件---------*/
    connect(ui->btnPrev, &QPushButton::clicked, this, [=]{
        if (currentViewRowIndex>0)
        {
            QString URL = model->data(model->index(currentViewRowIndex-1, 6)).toString();
            mplayer->setMedia(QUrl::fromLocalFile(URL));
            QItemSelectionModel *selectionModel = view->selectionModel();
            selectionModel->select(QItemSelection(view->model()->index(currentViewRowIndex, 0, QModelIndex()),
                                                  view->model()->index(currentViewRowIndex, 5, QModelIndex())),
                                   QItemSelectionModel::Clear);
            selectionModel->select(QItemSelection(view->model()->index(currentViewRowIndex-1, 0, QModelIndex()),
                                                  view->model()->index(currentViewRowIndex-1, 5, QModelIndex())),
                                   QItemSelectionModel::Select);
            view->selectionModel()->setCurrentIndex(model->index(currentViewRowIndex-1, 0), QItemSelectionModel::Select);
        }
    });

    /*-----------播放键事件-----------*/
    isPlay = false;
    connect(ui->btnPlay, &QPushButton::clicked, this, [=]{
        /*设置滑块长度*/
        ui->playerSlider->setRange(0, mplayer->duration());
        ui->allTime->setText(formatTime(mplayer->duration()));
        if (isPlay==false) // 按之前的状态为暂停状态，显示播放键
        {
            isPlay = !isPlay;
            mplayer->play();
            logoIconFont.setPixelSize(25);
            ui->btnPlay->setFont(logoIconFont);
            ui->btnPlay->setText(QChar(0xe90c)); //切换成暂停键

        }
        else
        {
            isPlay = !isPlay;
            mplayer->pause();
            logoIconFont.setPixelSize(30);
            ui->btnPlay->setFont(logoIconFont);
            ui->btnPlay->setText(QChar(0xe90d)); //切换成播放键
        }
        //        qDebug()<<"按键事件→现在播放状态是："<<isPlay;
    });


    /*-----positionChange事件，进度条随音乐播放往后挪-------*/
    connect(mplayer, &QMediaPlayer::positionChanged, ui->playerSlider, [=](int position){
        ui->playerSlider->setValue(position);
        ui->currentTime->setText(formatTime(position));
        musicPercent = (double)position/mplayer->duration();
        update();
        //        qDebug() << "positionChange事件 发生啦！" << mplayer->mediaStatus();
        //        if (position>=mplayer->duration()) resetPlayer(*mplayer);  //进度条走到头的时候重置一下播放按钮
    });


    /*-------slider拖动事件，实现拖放进度条音乐进度改变-------*/
    connect(ui->playerSlider, &QSlider::sliderReleased, this, [=]{
        int sliderCurrentPosition = ui->playerSlider->value();
        currentSeconds = sliderCurrentPosition;
        mplayer->setPosition(sliderCurrentPosition);
    });

    /*------mplayer的音乐长度改变事件，当新载入的音乐长度变换时，重置一下--------*/
    connect(mplayer, &QMediaPlayer::durationChanged, this, [=]{
        ui->allTime->setText(formatTime(mplayer->duration())) ;
        timeFreAxisXScale = mplayer->duration()/1000;
        timeAxisX->setRange(0, timeFreAxisXScale);
        update();
    });

    /*-------看看mediaplayer改变的事件------*/
    connect(mplayer, &QMediaPlayer::mediaStatusChanged, this, [=]{
        //        qDebug() <<"QMediaPlayer的状态改变啦："<< mplayer->mediaStatus();
        if(mplayer->mediaStatus()==QMediaPlayer::EndOfMedia) resetPlayer();
    });


    /*----------------------------拉拽文件进来后----------------------------*/
    connect(this, &PageTwo::dropfile, this, [=](QString filename){
        /*--------重画时域波形--------*/
        QList<qint16> rawdata;
        ReadWav(filename, rawdata);
        chart->removeSeries(series);
        series->clear();
        for (int i=0; i<rawdata.size(); i++)
        {
            *series << QPointF(i, rawdata[i]);
        }
        chartView->resize(chartView->size()+QSize(1, 1));
        chartView->resize(chartView->size()-QSize(1, 1));
        chart->addSeries(series);
        /*-------重画时频图------------*/
        drawSpecgram(image, rawdata);
        pixmap->convertFromImage(image);
        ui->cardTimeFreLayout->addWidget(specgram);
        ui->cardTimeFreLayout->setAlignment(Qt::AlignCenter);
        specgram->setPixmap(*pixmap);
        /*更新播放的音乐文件*/
        mplayer->setMedia(QUrl::fromLocalFile(filename));
        resetPlayer();

    });

}


void PageTwo::resetPlayer()
{
    //    qDebug()<<"当前音乐长度（ms）："<<mplayer.duration();
    mplayer->pause();
    isPlay=false;
    //    qDebug()<<"触发了reset事件→现在播放状态是："<<isPlay;
    logoIconFont.setPixelSize(30);
    ui->btnPlay->setFont(logoIconFont);
    ui->btnPlay->setText(QChar(0xe90d)); //切换成暂停状态，显示播放键
    ui->playerSlider->setValue(0);
    mplayer->stop();
}


void PageTwo::resizeEvent(QResizeEvent *)
{
    /*图片的自适应*/
    int wid = width()*0.88*0.52;
    int hei = wid*261/743;
    picture->setFixedSize(wid, hei); // 细节图的自适应
    specgram->setFixedSize(wid, hei*1.1); // 时频图的自适应
    //    timeScroll->setFixedSize(wid, hei*1.1);
}

bool PageTwo::eventFilter(QObject *watched, QEvent *event)
{
    /*======================画播放器的渐变背景色======================*/
    if(watched == ui->player && event->type()==QEvent::Paint)
    {
        QPainter painter(ui->player);
        painter.setPen(Qt::NoPen);
        QLinearGradient gradient(0,0,this->width(),0);
        gradient.setSpread(QGradient::PadSpread);
        gradient.setColorAt(0.0, QColor("#FAF6F5")); // FAF0F0 ,faf6f5
        gradient.setColorAt(1.0, QColor("#E4EAF2")); //BECDE5,e4eaf2
        painter.setBrush(gradient);
        painter.drawRect(0,10,ui->player->width(),ui->player->height());
    }
    /*=========================画坐标轴=========================*/
    if(watched==specgram && event->type()==QEvent::Paint)
    {
        QPainter myAxis(specgram);
        /*------画X轴-------*/
        myAxis.setFont(QFont("微软雅黑", 6));
        myAxis.setPen(QPen(QBrush(QColor("#BBBBBB")), 1.2));
        myAxis.drawLine(49, specgram->height()-29,
                        specgram->width()-10, specgram->height()-29); // X轴
        //        myAxis.drawText(QRectF(510,0,20,30), "???");
        int segmentXCount = 11;
        int specgram_wid = specgram->width();
        for (int i=0; i<segmentXCount+1; i++) {
            int show_number = timeFreAxisXScale/segmentXCount*i;
            //            qDebug() << show_number;
            myAxis.setPen(QPen(QBrush(QColor("#BBBBBB")), 0.9)); // 设置X刻度线颜色
            myAxis.drawLine(50+(((specgram_wid-70)*i)/segmentXCount)+3, specgram->height()-29,
                            50+(((specgram_wid-70)*i)/segmentXCount)+3, specgram->height()-29+4); // 刻度线位置
            myAxis.setPen(QPen(QBrush(QColor("#4A4A4A")), 1.0));  // X轴数字颜色
            myAxis.drawText(QRectF(50+(((specgram_wid-70)*i)/segmentXCount), specgram->height()-25, 20, 30),
                            QString::number(show_number)); // X轴数字位置
        }
        /*------画Y轴------*/
        myAxis.setPen(QPen(QBrush(QColor("#BBBBBB")), 1.1));
        myAxis.drawLine(49, 50, 49, specgram->height()-30); //Y轴
        int segmentYCount = 4;
        for (int i=0; i<segmentYCount+1; i++) {
            int show_number = (fs/nfft_)*imageHeight*(segmentYCount - i)/segmentYCount;
            myAxis.setPen(QPen(QBrush(QColor("#BBBBBB")), 1.0)); // 设置Y轴刻度线颜色
            myAxis.drawLine(43, 50+(specgram->height()-88)*i/segmentYCount+7,
                            47, 50+(specgram->height()-88)*i/segmentYCount+7);
            myAxis.setPen(QPen(QBrush(QColor("#4A4A4A")), 1.0));  // Y轴数字颜色
            myAxis.drawText(QRectF(7, 50+(specgram->height()-88)*i/segmentYCount, 32, 30),
                            Qt::AlignRight, QString::number(show_number)); // Y轴数字位置
        }
    }
    /*========================画滚动条======================*/
    if(watched==timeScroll && event->type()==QEvent::Paint)
    {// 时频图的滚动条
        QPainter scroll(timeScroll);
        scroll.setPen(Qt::NoPen);
        scroll.setBrush(QColor("#FFFFFF"));
        double x = musicPercent * timeScroll->width();
        scroll.drawRect(x,0,2,timeScroll->height());

    }
    if(watched==timeScroll2 && event->type()==QEvent::Paint)
    {// 波形图的滚动条
        QPainter scroll(timeScroll2);
        scroll.setPen(Qt::NoPen);
        scroll.setBrush(QColor("#000000"));
        double x = musicPercent * timeScroll2->width()*0.85-2;
        scroll.drawRect(x+50, 28, 2, timeScroll2->height()-68);
    }
    return  QWidget::eventFilter(watched, event);
}

void PageTwo::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasUrls()) event->acceptProposedAction();
    else event->ignore();
}


void PageTwo::dropEvent(QDropEvent *event)
{
    const QMimeData *mimeData = event->mimeData();
    if (mimeData->hasUrls())
    {
        QList<QUrl> urlList = mimeData->urls();
        voiceUrl = urlList.at(0).toLocalFile();
        emit dropfile(voiceUrl);
    }
    qDebug() << voiceUrl;
}



void PageTwo::ReadWav (const QString fileName, QList<qint16> &data)
{
    data.clear();
    struct wav_header_t
    {
        char chunkId[4]; //"RIFF" = 0x46464952
        quint32 chunkSize; //28 [+ sizeof(wExtraFormatBytes) + wExtraFormatBytes] + sum(sizeof(chunk.id) + sizeof(chunk.size) + chunk.size)
        char format[4]; //"WAVE" = 0x45564157
        char subchunk1ID[4]; //"fmt " = 0x20746D66
        quint32 subchunk1Size; //16 [+ sizeof(wExtraFormatBytes) + wExtraFormatBytes]
        quint16 audioFormat;
        quint16 numChannels;
        quint32 sampleRate;
        quint32 byteRate;
        quint16 blockAlign;
        quint16 bitsPerSample;
        //[quint16 wExtraFormatBytes;]
        //[Extra format bytes]

    };
    wav_header_t wavHeader;

    if (fileName != "") {
        QFile wavFile(fileName);
        if (!wavFile.open(QIODevice::ReadOnly))
        {
            qDebug() << "Error: Could not open file!";
            return;
        }

        //Read WAV file header
        QDataStream analyzeHeader (&wavFile);
        analyzeHeader.setByteOrder(QDataStream::LittleEndian);
        analyzeHeader.readRawData(wavHeader.chunkId, 4); // "RIFF"
        analyzeHeader >> wavHeader.chunkSize; // File Size
        analyzeHeader.readRawData(wavHeader.format,4); // "WAVE"
        analyzeHeader.readRawData(wavHeader.subchunk1ID,4); // "fmt"
        analyzeHeader >> wavHeader.subchunk1Size; // Format length
        analyzeHeader >> wavHeader.audioFormat; // Format type
        analyzeHeader >> wavHeader.numChannels; // Number of channels
        analyzeHeader >> wavHeader.sampleRate; // Sample rate
        analyzeHeader >> wavHeader.byteRate; // (Sample Rate * BitsPerSample * Channels) / 8
        analyzeHeader >> wavHeader.blockAlign; // (BitsPerSample * Channels) / 8.1
        analyzeHeader >> wavHeader.bitsPerSample; // Bits per sample


        //Search data chunk
        quint32 chunkDataSize = 0;
        QByteArray temp_buff;
        char buff[0x04];
        while (true)
        {
            QByteArray tmp = wavFile.read(0x04);
            temp_buff.append(tmp);
            int idx = temp_buff.indexOf("data");
            if (idx >= 0)
            {
                int lenOfData = temp_buff.length() - (idx + 4);
                memcpy(buff, temp_buff.constData() + idx + 4, lenOfData);
                int bytesToRead = 4 - lenOfData;
                // finish readind size of chunk
                if (bytesToRead > 0)
                {
                    int read = wavFile.read(buff + lenOfData, bytesToRead);
                    if (bytesToRead != read)
                    {
                        qDebug() << "Error: Something awful happens!";
                        return;
                    }
                }
                chunkDataSize = qFromLittleEndian<quint32>((const uchar*)buff);
                break;
            }
            if (temp_buff.length() >= 8)
            {
                temp_buff.remove(0, 0x04);
            }
        }
        if (!chunkDataSize)
        {
            qDebug() << "Error: Chunk data not found!";
            return;
        }

        //Reading data from the file
        int samples = 0;

        if (wavHeader.numChannels == 2)
        {
            //            saveFile.write("L\t R\r\n");
        }
        while (wavFile.read(buff, 0x04) > 0)
        {
            chunkDataSize -= 4;
            qint16 sampleChannel1 = qFromLittleEndian<qint16>((const uchar*)buff);
            qint16 sampleChannel2 = qFromLittleEndian<qint16>((const uchar*)(buff + 2));
            switch (wavHeader.numChannels) {
            case 1:
                //                saveFile.write(QString("%1\r\n %2\r\n").arg(sampleChannel1).arg(sampleChannel2).toUtf8());
                data << sampleChannel1 << sampleChannel2;
                //                qDebug() << sampleChannel1 << sampleChannel2;
                break;
            case 2:
                //                saveFile.write(QString("%1\t %2\r\n").arg(sampleChannel1).arg(sampleChannel2).toUtf8());
                break;
            }
            // check the end of the file
            if (chunkDataSize == 0 || chunkDataSize & 0x80000000)
            {
                break;
            }
        }
        ++samples;
        //        qDebug() << "Readed " << samples << " samples...";
        wavFile.close();
    }
}



PageTwo::~PageTwo()
{
    delete ui;
}


void PageTwo::myfft(QList<qint16> &data, QList<double> &fft)
{
    fft.clear();
    int len = data.size();
    fftw_complex *out, *in;
    fftw_plan p;
    int N= len;
    int i;
    int j;
    in = (fftw_complex*) fftw_malloc(sizeof(fftw_complex) * N);
    out = (fftw_complex*) fftw_malloc(sizeof(fftw_complex) * N);
    for( i=0; i < N; i++)
    {
        in[i][0] = data[i];
        in[i][1] = 0.0;
    }
    p = fftw_plan_dft_1d(N, in, out, FFTW_FORWARD, FFTW_ESTIMATE);
    fftw_execute(p); /* repeat as needed*/
    double maxFFT=0;
    for(j = 0;j < N; j++)
    {
        double real = out[j][0] /100;
        double img = out[j][1] /100;
        double temp = sqrt(real*real + img*img);
        fft.append(temp);
        if (maxFFT<temp) maxFFT=temp;
    }
    fftw_destroy_plan(p);
    fftw_free(in);
    fftw_free(out);

}


void PageTwo::myfft(QList<double> &data, QList<double> &fft)
{
    fft.clear();
    int len = data.size();
    fftw_complex *out, *in;
    fftw_plan p;
    int N= len;
    int i;
    int j;
    in = (fftw_complex*) fftw_malloc(sizeof(fftw_complex) * N);
    out = (fftw_complex*) fftw_malloc(sizeof(fftw_complex) * N);
    for( i=0; i < N; i++)
    {
        in[i][0] = data[i];
        in[i][1] = 0.0;
    }
    p = fftw_plan_dft_1d(N, in, out, FFTW_FORWARD, FFTW_ESTIMATE);
    fftw_execute(p); /* repeat as needed*/
    //    double maxFFT=DBL_MIN;
    //    double minFFT=DBL_MAX;
    for(j = 0;j < N; j++)
    {
        double real = out[j][0];
        double img = out[j][1];
        double temp = sqrt(real*real + img*img);
        temp = 10 * log10(temp); //转换为dB
        fft.append(temp);
        //        qDebug()<<temp;
        if (testMax<temp) testMax=temp;
        if (testMin>temp) testMin=temp;
    }
    //        qDebug()<<"max:"<<testMax<<"，min:"<<testMin;
    fftw_destroy_plan(p);
    fftw_free(in);
    fftw_free(out);
}


void PageTwo::drawSpecgram(QImage &image, QList<qint16> &data)
{
    //    image.setPixel(i,100,qRgb(255,255,255));
    int dataLength_ = data.size();
    //    int fs = 44100;
    //    int nfft_ = 4410;
    int overlap_ = nfft_/2;
    int stepWidth_ = nfft_ - overlap_;
    int numFrame_ = (dataLength_- nfft_ + stepWidth_) / stepWidth_;
    //    int imageHeight = 1000;
    int imageWeight = numFrame_;
    //    qDebug() <<"帧数："<< numFrame_;

    image = QImage(imageWeight, imageHeight, QImage::Format_ARGB32);
    image.fill(QColor("#EF80A2"));


    /*对每帧做处理*/
    for (int i=0; i<numFrame_;++i) {
        int startIndex = i * stepWidth_;
        QList<double> dataFrame;
        dataFrame.clear();

        /*对单独一帧的每个点乘以汉明窗*/
        for (int k=0; k<nfft_; ++k) {
            dataFrame << data[startIndex+k]*hanmming[i];
        }

        /*对单独一帧做FFT*/
        QList<double> dataFrameFFT;
        myfft(dataFrame, dataFrameFFT);

        /*将点导入image中*/
        for (int k=0; k<imageHeight; ++k) {
            QRgb color;
            int value = (int)dataFrameFFT[k];
            myColorMap(value, color);
            image.setPixel(i, imageHeight-k-1, color);  //对每一个点着色
        }

    }
    //    qDebug() << "MAX:" << testMax << "，    MIN:" <<testMin;
}

void RGB_to_HSL(double &R, double &G, double &B)
{
    QColor color;
    color.setRgb(R, G, B);
    //    R = color.hue()/359 * 255;
    R = color.hsvHue();
    G = color.saturation();
    B = color.lightness();

}


void PageTwo::myColorMap(int &value, QRgb &rgb)
{

    double m_minBound = -9;
    double m_maxBound = 68;
    const double vii = (value-m_minBound)/(m_maxBound-m_minBound);
    //    qDebug() << vii;
    double H1 = 39, S1 = 5, L1 = 38;  // 深紫 输入RGB值，输出HSV值
    double H2 = 93, S2 = 15, L2 = 96;  // 紫
    double H3 = 0, S3 = 0, L3 = 0;  //红1
    double H4 =255, S4 = 0, L4 =0;   //红2
    double H5 =255, S5 = 222, L5 =70;  // 黄
    double H6 =253, S6 = 255, L6 =255;  //淡黄
    RGB_to_HSL(H1, S1, L1);
    RGB_to_HSL(H2, S2, L2);
    RGB_to_HSL(H3, S3, L3);
    RGB_to_HSL(H4, S4, L4);
    RGB_to_HSL(H5, S5, L5);
    RGB_to_HSL(H6, S6, L5);
    double  c1=0.45, c2=0.48, c3=0.75;
    //    double  c1=0.55, c2=0.78, c3=0.95;


    double H=H1, S=S1, L=L1;
    if (vii>=0 && vii<c1)
    {
        H = (H1-H2)/(0-c1)*(vii-0) + H1;
        S = (S1-S2)/(0-c1)*(vii-0) + S1;
        L = (L1-L2)/(0-c1)*(vii-0) + L1;
    }
    else if (vii>=c1 && vii<c2)
    {
        H = (H2-H3)/(c1-c2)*(vii-c1) + H2;
        S = (S2-S3)/(c1-c2)*(vii-c1) + S2;
        L = (L2-L3)/(c1-c2)*(vii-c1) + L2;
    }
    else if (vii>=c2 && vii<c3)
    {
        H = (H4-H5)/(c2-c3)*(vii-c2) + H4;
        S = (S4-S5)/(c2-c3)*(vii-c2) + S4;
        L = (L4-L5)/(c2-c3)*(vii-c2) + L4;
    }
    else if (vii>=c3 && vii<=1)
    {
        H = (H5-H6)/(c3-1)*(vii-c3) + H5;
        S = (S5-S6)/(c3-1)*(vii-c3) + S5;
        L = (L5-L6)/(c3-1)*(vii-c3) + L5;
    }
    //    if (H>255) qDebug() <<"H："<< H;
    //    if (S>255) qDebug() <<"S："<< S;
    //    if (L>255) qDebug() <<"L："<< L;



    //    QColor testColor;
    //    testColor.setRgb(39,5,38);
    //    qDebug() << testColor.hue();
    //    qDebug() << testColor.saturation();
    //    qDebug() << testColor.lightness();
    //    testColor.setHsv(testColor.hsvHue(),testColor.saturation(),testColor.value());

    QColor color;
    color.setHsl(H,S,L);
    rgb = color.rgb();
}

void PageTwo::showDBS(QSqlDatabase db, const QString categorySub)
{
//    extern QSqlDatabase &m_db;
    m_db = db;
    titleName = categorySub;
    model = new QSqlQueryModel(this);
    model->setQuery(QString("SELECT date, info, isNormal, duration, fs, memo, url FROM form "
                            "WHERE categorySub=='%1'").arg(categorySub), db);
    model->setHeaderData(0, Qt::Horizontal, "日期");
    model->setHeaderData(1, Qt::Horizontal, "文件描述");
    model->setHeaderData(2, Qt::Horizontal, "类型");
    model->setHeaderData(3, Qt::Horizontal, "时长");
    model->setHeaderData(4, Qt::Horizontal, "采样率");
    model->setHeaderData(5, Qt::Horizontal, "备注");
    view = new QTableView(ui->cardList);
    ui->cardListLayout->addWidget(view);
    view->setModel(model);
    view->setSelectionBehavior(QAbstractItemView::SelectRows);
    view->hideColumn(6);


    view->setStyleSheet("QScrollBar:vertical{"
                        "background:#FFFFFF;"
                        "padding-top: 0px;"
                        "padding-bottom:0px;"
                        "padding-left:4px;" // 左预留
                        "padding-right:4px;"  // 右预留
                        "border: 0px"
                        "}"
                        "QScrollBar::horizontal{"
                        "background: white;"
                        "padding: 4px, 4px, 0px, 0px;"
                        "border: 0px;"
                        "}"
                        "QScrollBar::handle{"
                        "background: #cadce7;" // 滑块颜色
                        "border-radius:6px;"
                        "min-height:50px;"
                        "}"
                        "QScrollBar::handle:hover{"
                        "background: #4ea0ea;"
                        "}"
                        "QScrollBar::add-line{"
                        "border-style:outset;"
                        "}"
                        "QScrollBar::sub-line{"
                        "border:0px;"
                        "}"
                        "QScrollBar::sub-page{"
                        "background: white;"
                        "}"
                        "QScrollBar::add-page{"
                        "background:white;"
                        "}"
                        "QTableView {"
                        "color: #3a3a3a;" //表格内文字颜色
                        "gridline-color:white;" //表格内框颜色
                        "background-color: white;"
                        "alternate-background-color: #f5f5f5;" // 奇偶行颜色
                        "selection-color: white;" //选中时颜色
                        "selection-background-color: #4ea0ea;"  //选中的背景色
                        "border: 0px;"
                        "padding: 2px 4px;"
                        "height: 20;"
                        "}"
                        "QHeaderView{"
                        "color: #5b5b5b;"
                        "font: bold 8pt;"
                        "background-color: white;"
                        "border: 0px;"
                        "}");
    view->setFont(QFont("微软雅黑", 8));
    view->setAlternatingRowColors(true);
    view->resizeRowsToContents();

    /*----------------选择列表里的文件后----------------*/
    connect(view->selectionModel(), &QItemSelectionModel::currentRowChanged, this, [=](QModelIndex currentIndex, QModelIndex prevIndex){
        if (currentIndex!=prevIndex)
        {
            currentViewRowIndex = currentIndex.row();
            auto url = model->data(model->index(currentIndex.row(), 6)).toString();
            /*--------重画时域波形--------*/
            QList<qint16> rawdata;
            ReadWav(url, rawdata);
            chart->removeSeries(series);
            series->clear();
            for (int i=0; i<rawdata.size(); i++)
            {
                *series << QPointF(i, rawdata[i]);
            }
            chartView->resize(chartView->size()+QSize(1, 1));
            chartView->resize(chartView->size()-QSize(1, 1));
            chart->addSeries(series);
            /*-------重画时频图------------*/
            drawSpecgram(image, rawdata);
            pixmap->convertFromImage(image);
            ui->cardTimeFreLayout->addWidget(specgram);
            ui->cardTimeFreLayout->setAlignment(Qt::AlignCenter);
            specgram->setPixmap(*pixmap);
            /*---------重置播放列表---------*/
            mplayer->setMedia(QUrl::fromLocalFile(url));
            resetPlayer();
            /*---------设置播放器标题--------*/
            auto info = model->data(model->index(currentIndex.row(), 1)).toString();
            auto memo = model->data(model->index(currentIndex.row(), 5)).toString();
            auto date = model->data(model->index(currentIndex.row(), 0)).toString();
            auto isNormal = model->data(model->index(currentIndex.row(), 2)).toString();
            ui->musicName->setText(info);
            ui->windFarm->setText(memo);
            ui->date->setText(date);
            if(isNormal=="正常") ui->musicLogo->setStyleSheet("background-color: #4ea0ea;"
                                                            "border-radius: 10px;"
                                                            "color: white;");
            else ui->musicLogo->setStyleSheet("background-color: #eb4f50;"
                                              "border-radius: 10px;"
                                              "color: white;");


        }

    });




}

void PageTwo::showPixmap(QString str)
{
    picture->setPixmap(QPixmap(str));
}

void PageTwo::getFileName(QString path)
{
    /*-----------------遍历文件夹---------------*/
    QDir dir(path);
    QStringList nameFilters;
    dir.setFilter(QDir::Dirs|QDir::Files); // 保留目录和文件
    dir.setSorting(QDir::DirsFirst); //先显示目录
    QFileInfoList list = dir.entryInfoList(); //获取文件信息列表


//    QSqlDatabase tempDb = QSqlDatabase::addDatabase("temp");
    QSqlQuery query(m_db);

    for (int i=0; i!=list.size(); i++)
    {
        QFileInfo fileInfo = list.at(i);
        if(fileInfo.fileName()=="."|fileInfo.fileName()=="..") continue;
        if(fileInfo.isDir())
        {
            getFileName(fileInfo.filePath());
        }
        else
        {
            if (fileInfo.suffix()!="wav") continue; // 不是wav文件就不理他！

            /*------记下字段信息-----*/
            QString _validInfo = fileInfo.absoluteFilePath().section('/', -3, -1);
            QString _categoryPri = _validInfo.section('/', 0, 0);
            QString _categorySub = _validInfo.section('/', 1, 1);
            QString _filename = _validInfo.section('/', -1, -1).section('.', 0, 0);
            QString _date = _filename.section('_', 0, 0);
            QString _info = _filename.section('_', 1, 1);
            QString _isNormal = _filename.section('_', 2, 2);
            int _duration = _filename.section('_', 3, 3).toInt();
            int _fs = _filename.section('_', 4, 4).toInt();
            QString _memo = _filename.section('_', 5, 5);
            QString _url = fileInfo.absoluteFilePath();

            /*-------写进数据库-------*/
            query.exec(QString("INSERT INTO form(categoryPri, categorySub, date, info, isNormal, duration, fs, memo, url)"
                       "VALUES ('%1', '%2', '%3', '%4', '%5', %6, %7, '%8', '%9')")
                       .arg(_categoryPri)
                       .arg(_categorySub)
                       .arg(_date)
                       .arg(_info)
                       .arg(_isNormal)
                       .arg(_duration)
                       .arg(_fs)
                       .arg(_memo)
                       .arg(_url));

            //            qDebug()<<_categoryPri<<" "<<_categorySub<<" "<<_date<<_info<<_isNormal<<_duration<<_fs<<_memo<<_url;
//            qDebug() << QString("【种类】%1，%2，【日期】%3，【描述】%4，【正常吗】%5，【时长】%6，【采样率】%7，【备注】%8")
//                        .arg(_categoryPri).arg(_categorySub).arg(_date).arg(_info)
//                        .arg(_isNormal).arg(_duration).arg(_fs).arg(_memo);
        }
    }
}


void PageTwo::updateDatabase()
{
    QSqlQuery query = QSqlQuery(m_db);
    query.exec("DELETE FROM form");//清空文件夹

    QTimer *timer = new QTimer;
    timer->setSingleShot(true);
    QString path = "D:\\Code\\QT\\VoicePrint2\\data";
//    timer->setInterval(1000);

    //遍历文件夹
    getFileName(path);
    model->clear();
    model->setQuery(QString("SELECT date, info, isNormal, duration, fs, memo, url FROM form "
                            "WHERE categorySub=='%1'").arg(titleName), m_db);
    model->setHeaderData(0, Qt::Horizontal, "日期");
    model->setHeaderData(1, Qt::Horizontal, "文件描述");
    model->setHeaderData(2, Qt::Horizontal, "类型");
    model->setHeaderData(3, Qt::Horizontal, "时长");
    model->setHeaderData(4, Qt::Horizontal, "采样率");
    model->setHeaderData(5, Qt::Horizontal, "备注");
    while(model->canFetchMore()) model->fetchMore();
    view->setModel(model);
    view->setSelectionBehavior(QAbstractItemView::SelectRows);
    view->hideColumn(6);
    view->setSortingEnabled(true);
//    connect(timer, &QTimer::timeout, this, [=]{

//    });

}
