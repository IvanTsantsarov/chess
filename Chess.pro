QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    chessboard.cpp \
    chesselement.cpp \
    chessfigure.cpp \
    chesssquare.cpp \
    chessview.cpp \
    draggablerect.cpp \
    figurebishop.cpp \
    figureking.cpp \
    figureknight.cpp \
    figurepawn.cpp \
    figurequeen.cpp \
    figurerook.cpp \
    logic.cpp \
    logic_ext.cpp \
    main.cpp \
    mainwindow.cpp \
    player.cpp

HEADERS += \
    chessboard.h \
    chessdefines.h \
    chesselement.h \
    chessfigure.h \
    chesssquare.h \
    chessview.h \
    draggablerect.h \
    figurebishop.h \
    figureking.h \
    figureknight.h \
    figurepawn.h \
    figurequeen.h \
    figurerook.h \
    logic.h \
    mainwindow.h \
    player.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    trash.txt
