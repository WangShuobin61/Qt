QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

MOC_DIR         = temp/moc
RCC_DIR         = temp/rcc
UI_DIR          = temp/ui
OBJECTS_DIR     = temp/obj
DESTDIR         = bin

#QMAKE_CXXFLAGS += /utf-8
# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    mvcamera.cpp

HEADERS += \
    mvcamera.h \
    mainwindow.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

#相机SDK
INCLUDEPATH += $$PWD/MVS/include
DEPENDPATH += $$PWD/MVS/include
#添加库文件
LIBS += -L$$PWD/MVS/lib -lHCNetSDK
#LIBS += -L$$PWD/MVS/lib -lHCCore.lib
#LIBS += -L$$PWD/MVS/lib -lPlayCtrl.lib
#LIBS += -L$$PWD/MVS/lib -lGdiPlus.lib
#LIBS += -L$$PWD/MVS/lib -lHCAlarm.lib
#LIBS += -L$$PWD/MVS/lib -lHCGeneralCfgMgr.lib
#LIBS += -L$$PWD/MVS/lib -lHCPreview.lib
#LIBS += -L$$PWD/MVS/lib -lMvCameraControl.lib

#win32 {
#         LIBS += -LD:/Anaconda/libs -lpython311
#      }

#INCLUDEPATH += C:/Users/Andy/AppData/Roaming/Python/Python311/site-packages/paddle

RESOURCES += \
    res.qrc
