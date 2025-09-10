#ifndef FLOATINGWINDOWS_H
#define FLOATINGWINDOWS_H

#include <QWidget>
#include <QVBoxLayout>
#include <QTextEdit>
#include <QPushButton>
#include <QGroupBox>
#include <QMutex>

class Index;

class FloatingWindows : public QObject
{
    Q_OBJECT
public:
    explicit FloatingWindows(Index *parent = nullptr);
    ~FloatingWindows();

    // 创建悬浮窗口的函数
    void createFloatingWindow();
    // 关闭悬浮窗口的函数
    void closeFloatingWindow();
    void closeFloatingWindowplus();

    // 获取悬浮窗口布局的方法
    QVBoxLayout* getFloatingLayout() const { return m_floatingLayout; }

    // 向悬浮窗口添加进度条的方法
    void addProgressBar(int seconds, const QString &deviceName);

private:
    Index *m_parent; // 指向Index类的指针
    QWidget *m_floatingWindow; // 悬浮窗口
    QVBoxLayout *m_floatingLayout; // 悬浮窗口布局
    int m_activeProgressBars; // 活跃进度条计数器
    QMutex m_mutex; // 互斥锁，用于线程安全

    // 查找标题为"管控记录"的容器
    QGroupBox* findChartContainer();

    // 添加进度条的实现方法
    void addProgressBarImpl(int seconds, const QString &deviceName);

signals:

};

#endif // FLOATINGWINDOWS_H