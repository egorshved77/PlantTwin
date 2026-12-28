QT       += core gui serialport charts

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = PlantTwin
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    serialmanager.cpp \
    sensordata.cpp \
    plantavatar.cpp \
    thresholdpanel.cpp

HEADERS += \
    mainwindow.h \
    serialmanager.h \
    sensordata.h \
    plantavatar.h \
    thresholdpanel.h

TRANSLATIONS += \
    translations/PlantTwin_pl.ts \
    translations/PlantTwin_en.ts

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
