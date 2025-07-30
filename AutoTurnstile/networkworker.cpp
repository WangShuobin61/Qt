#include "networkworker.h"
#include "floatingwindows.h"
#include "controllog.h"
#include <QDebug>
#include <QNetworkProxy>

NetworkWorker::NetworkWorker(const QString &ip, int port, const QByteArray &command, QObject *parent) : QObject(parent), ip(ip), port(port), command(command) {}

void NetworkWorker::doWork() {
    QTcpSocket socket;
    socket.setProxy(QNetworkProxy::NoProxy);
    socket.connectToHost(ip, port);

    bool success = false;
    QString error;

    if (!socket.waitForConnected(5000)) {
        error = socket.errorString();
        qDebug() << "连接失败:设备" << ip << "端口" << port << "错误信息:" << error;
        ControlLog::writeLog("system", "连接失败:设备" + ip + "端口" + QString::number(port) + "错误信息:" + error, 2);
        // 触发关闭悬浮窗的信号
        emit closeFloatingWindow();
    } else {
        QByteArray data = command;
        qint64 bytesSent = socket.write(data);

        if (bytesSent == -1) {
            error = socket.errorString();
            qDebug() << "发送失败:设备" << ip << "端口" << port << "错误信息:" << error;
            ControlLog::writeLog("system", "发送失败:设备" + ip + "端口" + QString::number(port) + "错误信息:" + error, 2);
        } else {
            socket.waitForBytesWritten(1000);
            success = true;
        }
        socket.disconnectFromHost();
    }

    emit resultReady(success, error);
    emit finished();
}