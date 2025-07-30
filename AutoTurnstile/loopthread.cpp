#include "loopthread.h"
#include "controllog.h"
#include <QDateTime>
#include <QMutexLocker>
#include <QDebug>

LoopThread::LoopThread(QObject *parent) : QThread(parent), m_running(false) {}

LoopThread::~LoopThread() {
    stopThread();
}

void LoopThread::startThread() {
    QMutexLocker locker(&m_mutex);
    m_running = true;
    if (!isRunning()) {
        start();
    }
}

void LoopThread::stopThread() {
    {
        QMutexLocker locker(&m_mutex);
        m_running = false;
        m_condition.wakeAll(); // 唤醒等待的线程
    } // 释放锁
    // 移除wait()调用，避免阻塞UI线程
}

void LoopThread::run() {
    while (true) {
        {
            QMutexLocker locker(&m_mutex);
            if (!m_running) break;
        }
        //循环逻辑
        QStringList logLines = ControlLog::readLog(50);
        if (logLines != m_lastLogLines) {
            m_lastLogLines = logLines;
            emit logUpdated(logLines);
        }
        // 使用QWaitCondition实现可中断的等待
        QMutexLocker locker(&m_mutex);
        if (m_running) { // 再次检查，防止竞态条件
            m_condition.wait(&m_mutex, 1000);
        }
    }
}
