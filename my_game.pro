QT       += core gui widgets multimedia
QT       += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    gamewidget.cpp \
    maze.cpp \
    recordsmanager.cpp \
    soundmanager.cpp

HEADERS += \
    mainwindow.h \
    gamewidget.h \
    maze.h \
    recordsmanager.h \
    soundmanager.h

FORMS += \
    mainwindow.ui

DISTFILES += \
    images/rabbit.png \
    images/wolf.png

RESOURCES += \
    resources.qrc

CONFIG += resources_big