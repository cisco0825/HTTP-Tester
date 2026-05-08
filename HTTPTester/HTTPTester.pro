QT += core gui widgets network

CONFIG += c++17
CONFIG -= app_bundle

TARGET = HTTPTester
TEMPLATE = app

# Output directory
DESTDIR = $$PWD/bin
OBJECTS_DIR = $$PWD/build/obj
MOC_DIR = $$PWD/build/moc
RCC_DIR = $$PWD/build/rcc
UI_DIR = $$PWD/build/ui

SOURCES += \
    src/main.cpp \
    src/mainwindow.cpp \
    src/httpclient.cpp \
    src/parameditor.cpp \
    src/responseviewer.cpp \
    src/logmanager.cpp

HEADERS += \
    src/mainwindow.h \
    src/httpclient.h \
    src/parameditor.h \
    src/responseviewer.h \
    src/logmanager.h

# Default rules for deployment
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target