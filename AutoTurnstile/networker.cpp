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
    connect(worker.data(), &NetworkWorker::closeFloatingWindow, this, &networker::closeFloatingWindow);
    connect(worker.data(), &NetworkWorker::finished, thread, &QThread::quit);
    connect(worker.data(), &NetworkWorker::finished, worker.take(), &QObject::deleteLater);
    connect(thread, &QThread::finished, thread, &QThread::deleteLater);

    thread->start();
}