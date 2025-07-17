#include "networker.h"
#include <QDebug>
#include <QNetworkProxy>

networker::networker() {}

bool networker::sendCommand(const QString &ip, int port, const QByteArray &command) {
    QTcpSocket socket;
    socket.setProxy(QNetworkProxy::NoProxy); // 禁用代理
    socket.connectToHost(ip, port);// 连接到主机
    
    if (!socket.waitForConnected(5000)) {
        qDebug() << "连接失败:" << socket.errorString();
        return false;
    }
    
    QByteArray data = command;// 直接使用字节数组
    qint64 bytesSent = socket.write(data);// 发送数据
    
    if (bytesSent == -1) {
        qDebug() << "发送失败:" << socket.errorString();
        socket.disconnectFromHost();
        return false;
    }
    
    socket.waitForBytesWritten(1000);// 等待数据发送完成 1000 毫秒
    socket.disconnectFromHost();// 断开连接
    return true;
}
