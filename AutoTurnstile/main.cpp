#ifdef _WIN32
#include <windows.h>
#endif

#include "widget.h"
#include "map.h"
#include <QApplication>
#include <QIcon>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setWindowIcon(QIcon(":/resources/images/ai_logo.png"));

    getGlobalMap();
    Widget w;
    w.show();
    return a.exec();
}
