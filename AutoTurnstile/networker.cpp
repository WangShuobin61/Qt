#include "networker.h"
#include "networkworker.h"
#include <QDebug>
#include <QNetworkProxy>
#include <QTcpSocket>
#include <QThread>

// networker实现
networker::networker(QObject *parent) : QObject(parent) {}

void networker::sendCommand(const QString &ip, int port, const QByteArray &command) {
    QScopedPointer<NetworkWorker> worker(new NetworkWorker(ip, port, command));
    QThread *thread = new QThread();

    worker->moveToThread(thread);
    connect(thread, &QThread::started, worker.data(), &NetworkWorker::doWork);
    connect(worker.data(), &NetworkWorker::resultReady, this, &networker::commandSent);
    connect(worker.data(), &NetworkWorker::finished, thread, &QThread::quit);
    connect(worker.data(), &NetworkWorker::finished, worker.take(), &QObject::deleteLater);
    connect(thread, &QThread::finished, thread, &QThread::deleteLater);

    thread->start();
}
//     QTcpSocket socket;
//     socket.setProxy(QNetworkProxy::NoProxy);
//     socket.connectToHost(ip, port);

//     bool success = false;
//     QString error;

//     if (!socket.waitForConnected(5000)) {
//         error = socket.errorString();
//         qDebug() << "连接失败:" << error;
//     } else {
//         QByteArray data = command;
//         qint64 bytesSent = socket.write(data);

//         if (bytesSent == -1) {
//             error = socket.errorString();
//             qDebug() << "发送失败:" << error;
//         } else {
//             socket.waitForBytesWritten(1000);
//             success = true;
//         }
//         socket.disconnectFromHost();
//     }

//     emit resultReady(success, error);
// }

// void networker::sendCommand(const QString &ip, int port, const QByteArray &command) {
//     NetworkThread *thread = new NetworkThread(ip, port, command, this);
//     connect(thread, &NetworkThread::resultReady, this, &networker::commandSent);
//     connect(thread, &NetworkThread::finished, thread, &QObject::deleteLater);
//     thread->start();
// }
