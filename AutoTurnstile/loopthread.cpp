#include "loopthread.h"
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
        QString currentTime = QDateTime::currentDateTime().toString("yyyy/MM/dd HH:mm:ss");
        qDebug() << "[readLog] Current time:" << currentTime;
        
        // 使用QWaitCondition实现可中断的等待
        QMutexLocker locker(&m_mutex);
        if (m_running) { // 再次检查，防止竞态条件
            m_condition.wait(&m_mutex, 1000);
        }
    }
}