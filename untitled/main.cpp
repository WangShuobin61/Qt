#include "mainwindow.h"

#include <QApplication>
#include <QList>
#include <QtDebug>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QList<int> l{1,2,3,4,5,6,7,8};
    for(auto it:l)
    {
        qDebug() << it;
    }
    MainWindow w;
    w.show();
    return a.exec();
}
