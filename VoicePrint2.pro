#-------------------------------------------------
#
# Project created by QtCreator 2020-02-22T06:39:38
#
#-------------------------------------------------

QT       += core gui
QT += multimedia
QT += charts
QT += sql
QT += winextras
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = VoicePrint2
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

CONFIG += c++11

SOURCES += \
        cardtag.cpp \
        main.cpp \
        mainwindow.cpp \
        navigationbar.cpp \
        pagehome.cpp \
        pagetwo.cpp \
        samplecount.cpp \
        sql.cpp \
        volumebutton.cpp

HEADERS += \
        cardtag.h \
        mainwindow.h \
        navigationbar.h \
        pagehome.h \
        pagetwo.h \
        samplecount.h \
        sql.h \
        sqlconnection.h \
        volumebutton.h
    fftw-3.3.5-dll64/fftw3.h


FORMS += \
        mainwindow.ui \
        pagehome.ui \
        pagetwo.ui

LIBS  +=  $$PWD/fftw-3.3.5-dll64/libfftw3-3.lib

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
