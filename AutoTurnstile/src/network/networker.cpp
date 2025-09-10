#include "networker.h"
#include "networkworker.h"
#include <QDebug>
#include <QNetworkProxy>
#include <QTcpSocket>
#include <QThread>

// networker实现
networker::networker(QObject *parent) : QObject(parent)
{
    m_debounceTimer = new QTimer(this);
    m_debounceTimer->setSingleShot(true);
    m_debounceTimer->setInterval(500); // 设置500ms的防抖时间
    m_isDebouncing = false;

    connect(m_debounceTimer, &QTimer::timeout, this, [=]() {
        m_isDebouncing = false;
        emit closeFloatingWindow(); // 超时后发出真正的关闭信号
    });
}

void networker::onCloseFloatingWindowReceived()
{
    if (!m_isDebouncing)
    {
        // 第一次收到信号，立即发出
        emit closeFloatingWindow();
        m_isDebouncing = true;
        m_debounceTimer->start();
    }
    else
    {
        // 短时间内再次收到信号，重置定时器
        m_debounceTimer->start();
    }
}

void networker::sendCommand(const QString &ip, int port, const QByteArray &command, const QString &deviceCode, const QString &deviceName) {
    QScopedPointer<NetworkWorker> worker(new NetworkWorker(ip, port, command, deviceCode, deviceName));
    QThread *thread = new QThread();

    worker->moveToThread(thread);
    connect(thread, &QThread::started, worker.data(), &NetworkWorker::doWork);
    connect(worker.data(), &NetworkWorker::resultReady, this, &networker::commandSent);
    connect(worker.data(), &NetworkWorker::closeFloatingWindow, this, &networker::onCloseFloatingWindowReceived);
    connect(worker.data(), &NetworkWorker::finished, thread, &QThread::quit);
    connect(worker.data(), &NetworkWorker::finished, worker.take(), &QObject::deleteLater);
    connect(thread, &QThread::finished, thread, &QThread::deleteLater);

    thread->start();
}