#ifdef _WIN32
#include <windows.h>
#endif

#include "widget.h"
#include "map.h"
#include "database.h"
#include "tcp_server.h"
#include <QApplication>
#include <QIcon>
#include <QDebug>

// #include <HCNetSDK.h>
// #include <plaympeg4.h>
// #include <DecodeCardSdk.h>
// #include <datatype.h>
// #include "mvcamera.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setWindowIcon(QIcon(":/resources/images/ai_logo.png"));

    // 在堆上创建数据库对象，确保其生命周期与应用程序一致
    database* db = new database();
    
    // 初始化数据库连接
    if (!db->initDatabase()) {
        qCritical() << "Failed to initialize database: 数据库初始化失败";
        delete db;
        return 1;
    }
    
    // 创建TCP服务器并传入数据库对象指针
    TcpServer server(db);
    
    // 启动服务器
    if (!server.start(6651)) {
        delete db;
        return 1;
    }

    getGlobalMap();
    Widget w;
    w.show();
    // bool ret = HASCamera::GetInstance()->login("192.168.1.65", 8000,"admin", "BJjywz12.3");
    // if (ret) { qDebug() << "摄像头登录成功";} else {qDebug() << "摄像头登录失败";  }

    int result = a.exec();
    
    // 清理资源
    delete db;
    
    return result;
}
