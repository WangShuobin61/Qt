#ifdef _WIN32
#include <windows.h>
#endif

#include "widget.h"
#include "map.h"
#include <QApplication>
#include <QIcon>
#include "tcp_server.h"
#include "database.h"

// #include <HCNetSDK.h>
// #include <plaympeg4.h>
// #include <DecodeCardSdk.h>
// #include <datatype.h>
// #include "mvcamera.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setWindowIcon(QIcon(":/resources/images/ai_logo.png"));

    getGlobalMap();
    Widget w;
    w.show();
    // bool ret = HASCamera::GetInstance()->login("192.168.1.65", 8000,"admin", "BJjywz12.3");
    // if (ret) { qDebug() << "摄像头登录成功";} else {qDebug() << "摄像头登录失败";  }

    database database;
    
    // 创建TCP服务器并传入数据库对象
    TcpServer server(&database);
    
    // 启动服务器
    if (!server.start(6651)) {
        return 1;
    }

    return a.exec();
}
