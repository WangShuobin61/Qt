#include "trea_test001.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    trea_test001 w;
    w.show();
    return a.exec();
}
