#include "widget.h"

#include <QApplication>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);// 创建一个应用程序对象
    Widget w;// 创建一个窗口对象
    w.show();// 显示窗口

    // QPushButton btn(&w);
    // QPushButton btn2("按钮2",&w);
    // btn2.move(100,100);
    // btn.setText("按钮1");
      //w.setWindowIconText("你好，世界！");//当鼠标悬停于窗口图标上时，就会显示该文本；也可能会显示此文本。这个文本一般是对窗口内容的简要说明。
    // btn2.resize(400,200);
    // QPushButton btn3("按钮3",&btn2);

    // btn3.resize(150,100);
    // QPushButton btn4("按钮4",&btn3);

    // w.setWindowTitle("你好，世界：");
    // w.setFixedSize(800,600);


    // btn.show();
    // btn2.show();

    return a.exec();// 执行应用程序
}
