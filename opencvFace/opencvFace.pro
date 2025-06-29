QT += core gui network multimedia multimediawidgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    main.cpp \
    widget.cpp

HEADERS += \
    widget.h

FORMS += \
    widget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

# 添加的 OpenCV 相关配置
INCLUDEPATH += D:/Apps/opencv/opencv-build/install/include

# 添加 OpenCV 库文件路径和库文件
win32: LIBS += -L D:/Apps/opencv/opencv-build/lib/ \
    -llibopencv_core4110.dll.a \
    -llibopencv_imgproc4110.dll.a \
    -llibopencv_highgui4110.dll.a \
    -llibopencv_imgcodecs4110.dll.a \
    -llibopencv_videoio4110.dll.a

# 添加 OpenCV DLL 文件路径（确保 DLL 文件在运行时可被找到）
win32: DEPENDPATH += D:/Apps/opencv/opencv-build/bin/
win32: CONFIG += debug_and_release
win32: CONFIG(debug, debug|release) {
    win32: DESTDIR = ./debug
    win32: QMAKE_RPATHLINK_PATH += D:/Apps/opencv/opencv-build/bin/
} else {
    win32: DESTDIR = ./release
    win32: QMAKE_RPATHLINK_PATH += D:/Apps/opencv/opencv-build/bin/
}
