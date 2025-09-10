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

signals:
    void logUpdated(const QStringList &logLines);

protected:
    void run() override;

private:
    QMutex m_mutex;
    QWaitCondition m_condition;
    bool m_running;
    QStringList m_lastLogLines;
};

#endif // LOOPTHREAD_H