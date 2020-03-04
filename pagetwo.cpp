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
    voiceUrl = "D:\\2019年12月8日\\A02-20000227110540.wav";
    QList<qint16> initdata;  // 声音波形文件
    ReadWav(voiceUrl, initdata);

    /*初始化字体文件*/
    int logoFontId = QFontDatabase::addApplicationFont("..\\VPsystem\\resource\\font\\icomoon.ttf");
    QString logoFontName = QFontDatabase::applicationFontFamilies(logoFontId).at(0);
    logoIconFont = QFont(logoFontName);
    logoIconFont.setPixelSize(30);

    /*------------------------------FFT--------------------------------*/
    ui->cardFFT->setTitle("FFT");
    ui->cardFFT->setMiniSize(270-5, 245-20); // 初始化大小

    //    int N = initdata.size();
    QList<double> fftData;
    myfft(initdata, fftData);

    /*画图*/
    QLineSeries *fftSeries = new QLineSeries();
    fftSeries->setUseOpenGL(true);
    for (int i=0; i<fftData.size()/20; i++)
    {
        *fftSeries << QPointF(i, fftData[i]);
    }
    QChart *fftChart = new QChart();
    fftChart->legend()->hide();
    fftChart->setBackgroundVisible(false);
    fftChart->addSeries(fftSeries);

    /*设置X坐标轴*/
    QValueAxis *fftAxisX = new QValueAxis;
    fftAxisX->setRange(0, 44100/20);    //设置范围
    fftAxisX->setLabelFormat("%u");   //设置刻度的格式
    fftAxisX->setGridLineVisible(false);
    fftAxisX->setLabelsFont(QFont("黑体", 7));   //网格线可见
    //    axisX->setTickCount();       //设置多少格
    //    axisX->setMinorTickCount(1);   //设置每格小刻度线的数目
    fftChart->addAxis(fftAxisX, Qt::AlignBottom);     //为chart设置X轴,并把轴附加到series线上

    /*设置Y坐标轴*/
    QValueAxis *fftAxisY = new QValueAxis;
    fftAxisY->setRange(0, 1);
    fftAxisY->setLabelsVisible(true);
    fftAxisY->setLabelFormat("%.1f");
    fftAxisY->setLabelsFont(QFont("黑体", 7));
    fftAxisY->setTickCount(3);
    fftAxisY->setMinorTickCount(2);
    fftChart->addAxis(fftAxisY, Qt::AlignLeft);

    //    fftChart->createDefaultAxes();

    QChartView *fftChartView = new QChartView(fftChart);
    fftChartView->setRenderHint(QPainter::Antialiasing);
    ui->cardFFTLayout->addWidget(fftChartView, Qt::AlignBottom);
    ui->cardFFTLayout->setContentsMargins(0, 40, 0, 0);
    ui->cardFFT->setStyleSheet("background-color: rgba(255,255,255,0)");




    /*------------------------------时频图--------------------------------*/
    ui->cardTimeFre->setTitle("时频图");
    ui->cardTimeFre->setMiniSize(270-5, 245-20);

    QImage image;
    //    QImage image(200, 200, QImage::Format_ARGB32);
    //    image.fill(QColor("#EF80A2"));//ef80a2
    //    for (int i = 0; i < 200; ++i) {
    //        image.setPixel(i,100,qRgb(255,255,255));
    //    }
    drawSpecgram(image, initdata);
    QLabel *specgram = new QLabel;
    QPixmap *pixmap=new QPixmap();
    pixmap->convertFromImage(image);
    ui->cardTimeFreLayout->addWidget(specgram);
    ui->cardTimeFreLayout->setAlignment(Qt::AlignCenter);
    specgram->setPixmap(*pixmap);
    specgram->setFixedSize(200,150);
    specgram->setScaledContents(true);
    specgram->setContentsMargins(20, 50, 20, 10);


    /**********----------------------时域波形-----------------------**********/

    ui->cardTime->setTitle("时域波形");
    ui->cardTime->setMiniSize(555-5, 250-22); // 初始化大小

    QLineSeries *series = new QLineSeries();
    series->setUseOpenGL(true);  // 开了OpenGL就不卡啦！
    for (int i=0; i<initdata.size(); i++)
    {
        *series << QPointF(i, initdata[i]);
    }
    QChart *chart = new QChart();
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
    timeAxisX->setRange(0,11);
    timeAxisX->setLabelFormat("%u");
    timeAxisX->setLabelsFont(QFont("黑体", 7));
    //    timeAxisX->setMinorTickCount(1);
    timeAxisX->setGridLineVisible(false);
    chart->addAxis(timeAxisX, Qt::AlignBottom);


    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    ui->cardTimeLayout->addWidget(chartView, Qt::AlignBottom);
    ui->cardTimeLayout->setContentsMargins(0, 50, 0, 0);
    ui->cardTime->setStyleSheet("background-color: rgba(255,255,255,0)"); // 将丑陋的背景灰色去掉




    /**********----------------------图片-----------------------**********/

    ui->cardPic->setTitle("图片");
    ui->cardPic->isTitleBarVisible(false);
    ui->cardPic->setMiniSize(540-5, 210-15);
    picture = new QLabel();
    picture->setPixmap(QPixmap("D:\\Code\\QT\\VoicePrint\\image\\icon\\intro_blade.png"));
    picture->setFixedSize(530, 200);
    picture->setScaledContents(true);
    ui->cardPicLayout->addWidget(picture);
    ui->cardPic->setStyleSheet("background-color: rgba(255,255,255,0)");

    /*--------------------------------------------------------------------*/

    ui->cardList->setTitle("音频列表");
    ui->cardList->setMiniSize(540-5, 290-25);

    /******---------------------------播放器-------------------------------*****/

    /*初始化要播放的音乐*/
    QMediaPlayer *mplayer = new QMediaPlayer(this);
    //    mplayer->setMedia(QUrl::fromLocalFile("..\\VoicePrint\\image\\music\\test.mp3"));

    mplayer->setMedia(QUrl::fromLocalFile("D:\\Code\\QT\\VoicePrint\\image\\music\\test.wav"));
    //    mplayer->setMedia(QUrl::fromLocalFile(voiceUrl));
    mplayer->setVolume(30);
    mplayer->setNotifyInterval(50);  // 设置position信号发送的时间间隔

    /*初始化QSS样式*/
    ui->playerSlider->setStyleSheet("#playerSlider::groove{"
                                    "height: 3px;"
                                    "background: transparant;"
                                    "}"
                                    "#playerSlider::sub-page{"
                                    "height: 3px;"
                                    "background: qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:0, stop:0 #71ff96, stop:0.5 #4eeae8, stop:1 #4ea0ea);"
                                    "}"
                                    "#playerSlider::add-page{"
                                    "height: 2px;"
                                    "background: #f1eff0;"
                                    "}"
                                    "#playerSlider::handle{"
                                    "width: 10px;"
                                    "height: 8px;"
                                    "background: #54a2ea;"                       "margin: -6px 0px -6px 0px;"
                                    "border-radius: 4px;"
                                    "margin: -4px, -4px, -6px, -6px;"
                                    "}");

    ui->player->installEventFilter(this); // 播放器的背景色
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
    ui->musicName->setText("叶片雷击故障");
    ui->windFarm->setFont(QFont("微软雅黑", 9));
    ui->windFarm->setText("海子洼风场");
    ui->machineID->setFont(QFont("微软雅黑", 9));
    ui->machineID->setText("A02机组");
    ui->date->setFont(QFont("微软雅黑", 9));
    ui->date->setText("20090202");
    ui->musicInfo->setStyleSheet("color: #525356;");

    /*-----------播放键事件-----------*/
    isPlay = false;
    connect(ui->btnPlay, &QPushButton::clicked, this, [=]{
        /*设置滑块长度*/
        ui->playerSlider->setRange(0, mplayer->duration());
        ui->allTime->setText(formatTime(mplayer->duration()));
        if (isPlay==false) // 按之前的状态为暂停状态，显示播放键
        {
            mplayer->play();
            logoIconFont.setPixelSize(25);
            ui->btnPlay->setFont(logoIconFont);
            ui->btnPlay->setText(QChar(0xe90c)); //切换成暂停键

        }
        else {
            mplayer->pause();
            logoIconFont.setPixelSize(30);
            ui->btnPlay->setFont(logoIconFont);
            ui->btnPlay->setText(QChar(0xe90d)); //切换成播放键
        }
        isPlay = !isPlay;
    });


    /*positionChange事件，进度条随音乐播放往后挪*/
    connect(mplayer, &QMediaPlayer::positionChanged, ui->playerSlider, [=](int position){
        ui->playerSlider->setValue(position);
        ui->currentTime->setText(formatTime(position));
        if (position>=mplayer->duration()) resetPlayer(*mplayer);
    });


    /*slider拖动事件，实现拖放进度条音乐进度改变*/
    connect(ui->playerSlider, &QSlider::sliderReleased, this, [=]{
        int sliderCurrentPosition = ui->playerSlider->value();
        currentSeconds = sliderCurrentPosition;
        mplayer->setPosition(sliderCurrentPosition);
    });

    /*mplayer状态改变事件*/
    connect(mplayer, &QMediaPlayer::durationChanged, this, [=]{
       ui->allTime->setText(formatTime(mplayer->duration())) ;
    });


    /*----------------------------拉拽文件进来后----------------------------*/
    connect(this, &PageTwo::dropfile, this, [=](QString filename){
        /*------重画FFT-------*/
        QList<qint16> rawdata;
        ReadWav(filename, rawdata);
        QList<double> fftdata;
        myfft(rawdata, fftdata);
        fftChart->removeSeries(fftSeries);
        fftSeries->clear();
        if (fftChart->series().isEmpty()){
            for (int i=0; i<fftdata.size()/20; i++)
            {
                *fftSeries << QPointF(i, fftdata[i]);
            }
        }
        fftChart->addSeries(fftSeries);
        fftChart->resize(fftChart->size()+QSize(1, 1));
        fftChart->resize(fftChart->size()-QSize(1, 1));
        /*--------重画时频图--------*/
        chart->removeSeries(series);
        series->clear();
        for (int i=0; i<initdata.size(); i++)
        {
            *series << QPointF(i, rawdata[i]);
        }
        chartView->resize(chartView->size()+QSize(1, 1));
        chartView->resize(chartView->size()-QSize(1, 1));
        chart->addSeries(series);

        /*---------重置播放列表---------*/
        mplayer->setMedia(QUrl::fromLocalFile(filename));
        resetPlayer(*mplayer);

    });

}


void PageTwo::resetPlayer(QMediaPlayer &mplayer)
{
    qDebug()<<"当前音乐长度（ms）："<<mplayer.duration();
    mplayer.pause();
    isPlay=false;
    logoIconFont.setPixelSize(30);
    ui->btnPlay->setFont(logoIconFont);
    ui->btnPlay->setText(QChar(0xe90d)); //切换成暂停状态，显示播放键
    ui->playerSlider->setValue(0);
}


void PageTwo::resizeEvent(QResizeEvent *)
{
    /*图片的自适应*/
    int wid = width()*0.88*0.52;
    int hei = wid*261/743;

    picture->setFixedSize(wid, hei);
}

bool PageTwo::eventFilter(QObject *watched, QEvent *event)
{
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
    double maxFFT=DBL_MIN;
    double minFFT=DBL_MAX;
    for(j = 0;j < N; j++)
    {
        double real = out[j][0];
        double img = out[j][1];
        double temp = sqrt(real*real + img*img);
        temp = 10 * log10(temp); //转换为dB
        fft.append(temp);
        if (maxFFT<temp) maxFFT=temp;
        if (minFFT>temp) minFFT=temp;
    }
    //    qDebug()<<"max:"<<maxFFT<<"，min:"<<minFFT;
    fftw_destroy_plan(p);
    fftw_free(in);
    fftw_free(out);
}


void PageTwo::drawSpecgram(QImage &image, QList<qint16> &data)
{
    //    image.setPixel(i,100,qRgb(255,255,255));
    int dataLength_ = data.size();
    int nfft_ = 4410;
    int overlap_ = 2205;
    int stepWidth_ = nfft_ - overlap_;
    int numFrame_ = (dataLength_- nfft_ + stepWidth_) / stepWidth_;
    int imageHeight = 1000;
    int imageWeight = numFrame_;
    qDebug() <<"帧数："<< numFrame_;

    //    QImage newImage(numFrame_, imageHeight, QImage::Format_ARGB32);
    //    newImage.fill(QColor("#EF80A2"));//ef80a2
    //    image = newImage;
    image = QImage(imageWeight, imageHeight, QImage::Format_ARGB32);
    image.fill(QColor("#EF80A2"));

    /*构造汉明窗*/
    QList<double> hanmming;
    hanmming.clear();
    for (int i = 0; i < nfft_; ++i) {
        double a = 0.46;
        double temp = (1-a) - a*cos(2*3.1415926*i/(nfft_-1));
        hanmming.insert(i, temp);
    }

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
            image.setPixel(i, imageHeight-k-1, color);

        }
    }
}


void PageTwo::myColorMap(int &value, QRgb &rgb)
{
    double m_minBound = 0;
    double m_maxBound = 100;
    const double vii = (value-m_minBound)/(m_maxBound-m_minBound);
    int red = 0,green = 0,blue = 0;
    if (vii>=0 && vii<0.25)
        blue = vii/0.25*255;
    else if (vii>=0.25 && vii<0.5 )
    {
        blue = (0.5-vii)/0.25*255;
        red =  (vii-0.25)/0.25*255;
    }
    else if (vii>=0.5 && vii<0.75 )
    {
        red =  255;
        green = (vii-0.5)/0.25*255;
    }
    else if (vii>=0.75 && vii<1)
    {
        red = 255;
        green = 255;
        blue =  (vii-0.75)/0.25*255;
    }
    else if (vii>=1)
    {
        red = 255, blue = 255, green = 255;
    }
    rgb = qRgb(red, green, blue);
    //    qDebug()<<"R："<<red;
    //    qDebug()<<"G："<<green;
    //    qDebug()<<"B："<<blue;
}

