#ifdef _WIN32
#include <windows.h>
#endif

#include "widget.h"
#include "map.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    getGlobalMap();
    Widget w;
    w.show();
    return a.exec();
}
