#include "widget.h"
#include <QApplication>
#include <QStringConverter>
#include <QTextStream>
#include <QFont>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 设置默认的文本编码为 UTF-8
    QTextStream out(stdout);
    out.setEncoding(QStringConverter::Utf8);

    // 设置全局字体
    QFont font("Microsoft YaHei", 9);
    a.setFont(font);

    AttendanceSystem w;
    w.show();

    return a.exec();
}
