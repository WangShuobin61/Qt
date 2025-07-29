#ifndef LOOPTHREAD_H
#define LOOPTHREAD_H

#include <QThread>
#include <QMutex>
#include <QWaitCondition>

class LoopThread : public QThread {
    Q_OBJECT
public:
    explicit LoopThread(QObject *parent = nullptr);
    ~LoopThread() override;

    void startThread();
    void stopThread();

protected:
    void run() override;

private:
    QMutex m_mutex;
    QWaitCondition m_condition;
    bool m_running;
};

#endif // LOOPTHREAD_H