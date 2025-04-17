#include "widget.h"

// 若使用Qt框架，需要确保正确包含Qt头文件路径。对于QApplication，通常应从QtWidgets模块引入
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Widget w;
    w.show();
    return a.exec();
}
