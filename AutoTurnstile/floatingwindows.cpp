#include "floatingwindows.h"
#include "index.h"
#include <QDebug>
#include <QTimer>
#include <QProgressBar>

FloatingWindows::FloatingWindows(Index *parent) : QObject(parent), m_parent(parent), m_floatingWindow(nullptr), m_floatingLayout(nullptr), m_activeProgressBars(0)
{
}

FloatingWindows::~FloatingWindows()
{
    closeFloatingWindow();
}

QGroupBox* FloatingWindows::findChartContainer()
{
    if (!m_parent) return nullptr;

    QList<QGroupBox*> groupBoxes = m_parent->findChildren<QGroupBox*>();
    for (QGroupBox* box : groupBoxes) {
        if (box->title() == "管控记录") {
            return box;
        }
    }
    return nullptr;
}

void FloatingWindows::createFloatingWindow()
{
    // 如果悬浮窗口已存在，则先关闭它
    closeFloatingWindow();

    // 查找标题为"管控记录"的容器
    QGroupBox* chartContainer = findChartContainer();

    if (chartContainer) {
        // 创建悬浮窗口，作为chartContainer的子窗口
        m_floatingWindow = new QWidget(chartContainer);
        // 移除Qt::Window标志，这样窗口会作为子窗口显示
        m_floatingWindow->setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
        m_floatingWindow->setStyleSheet("background-color: rgba(24, 35, 79, 0.8); border-radius: 5px;");

        // 获取controlLogTextEdit的位置和大小
        if (m_parent->controlLogTextEdit) {
            QRect textEditRect = m_parent->controlLogTextEdit->geometry();
            // 设置悬浮窗口的大小和位置与controlLogTextEdit相同
            m_floatingWindow->setGeometry(textEditRect);
        } else {
            // 如果找不到controlLogTextEdit，使用chartContainer的大小
            QSize containerSize = chartContainer->size();
            m_floatingWindow->resize(containerSize.width() * 0.9, containerSize.height() * 0.9);
            m_floatingWindow->move(
                (containerSize.width() - m_floatingWindow->width()) / 2,
                (containerSize.height() - m_floatingWindow->height()) / 2
            );
        }

        // 创建悬浮窗口的布局
        m_floatingLayout = new QVBoxLayout(m_floatingWindow);
        m_floatingLayout->setContentsMargins(10, 10, 10, 10);

        //添加关闭按钮
        QPushButton* closeButton = new QPushButton("关闭", m_floatingWindow);
        closeButton->setStyleSheet("background-color: #2c3c76; color: white; border-radius: 3px;");
        connect(closeButton, &QPushButton::clicked, this, &FloatingWindows::closeFloatingWindow);
        m_floatingLayout->addWidget(closeButton);

        // 显示悬浮窗口
        m_floatingWindow->show();
    } else {
        qDebug() << "未找到chartContainer容器，无法创建悬浮窗口";
    }
}

void FloatingWindows::closeFloatingWindow()
{
    if (m_floatingWindow) {
        // 添加100毫秒延迟后关闭窗口
        QTimer::singleShot(100, [this]() {
            m_floatingWindow->hide();
            // 断开与父窗口的关联，确保删除时不会影响父窗口
            m_floatingWindow->setParent(nullptr);
            delete m_floatingWindow;
            m_floatingWindow = nullptr;
            m_floatingLayout = nullptr; // 将布局指针也设置为nullptr
        });
    }
}
void FloatingWindows::closeFloatingWindowplus()
{
    if (m_floatingWindow && m_floatingLayout) {
        // 先清空悬浮窗内所有的控件
        while (QLayoutItem* item = m_floatingLayout->takeAt(0)) {
            if (QWidget* widget = item->widget()) {
                m_floatingLayout->removeWidget(widget);
                widget->hide();
                widget->deleteLater();
            }
            delete item;
        }

        // 然后执行关闭悬浮窗的逻辑
        QTimer::singleShot(100, [this]() {
            m_floatingWindow->hide();
            // 断开与父窗口的关联，确保删除时不会影响父窗口
            m_floatingWindow->setParent(nullptr);
            delete m_floatingWindow;
            m_floatingWindow = nullptr;
            m_floatingLayout = nullptr; // 将布局指针也设置为nullptr
        });
    }
}
// 向悬浮窗口添加进度条的方法
void FloatingWindows::addProgressBar(int seconds, const QString &deviceName)
{
    // 确保悬浮窗口已创建
    if (!m_floatingWindow || !m_floatingLayout) {
        createFloatingWindow();
        // 延迟添加进度条，确保悬浮窗口已创建完成
        QTimer::singleShot(100, [=]() {
            if (m_floatingWindow && m_floatingLayout) {
                addProgressBarImpl(seconds, deviceName);
            }
        });
    } else {
        addProgressBarImpl(seconds, deviceName);
    }
}
// 向悬浮窗口添加进度条的实现方法
void FloatingWindows::addProgressBarImpl(int seconds, const QString &deviceName)
{
    // 创建进度条
    QProgressBar* progressBar = new QProgressBar();
    progressBar->setRange(0, 100);
    progressBar->setValue(0);
    progressBar->setStyleSheet(
        "QProgressBar {border: 1px solid #2c3c76; border-radius: 3px; "
        "background-color: rgba(24, 35, 79, 0.5); color: white;}"
        "QProgressBar::chunk {background-color: #3498db;}");
    
    // 设置进度条格式，包含设备名称
    if (!deviceName.isEmpty()) {
        progressBar->setFormat(deviceName + " - %p%");
    } else {
        progressBar->setFormat("%p%");
    }
    progressBar->setTextVisible(true);
    m_floatingLayout->insertWidget(0, progressBar);

    // 增加活跃进度条计数
    m_mutex.lock();
    m_activeProgressBars++;
    m_mutex.unlock();

    // 计算每步的毫秒数
    int stepMs = (seconds * 1000) / 100;

    // 创建定时器更新进度条
    QTimer* timer = new QTimer(progressBar);
    int* progress = new int(0);
    connect(timer, &QTimer::timeout, [=]() {
        (*progress) += 1;
        progressBar->setValue(*progress);
        if (*progress >= 100) {
            timer->stop();
            // 延迟删除进度条
            QTimer::singleShot(500, [=]() {
                if (m_floatingLayout) {
                    m_floatingLayout->removeWidget(progressBar);
                }
                progressBar->deleteLater();
                delete progress;
                timer->deleteLater();

                // 减少活跃进度条计数
                m_mutex.lock();
                m_activeProgressBars--;
                int currentCount = m_activeProgressBars;
                m_mutex.unlock();

                // 确保计数不会变为负数
                if (currentCount < 0) {
                  m_mutex.lock();
                  m_activeProgressBars = 0;
                  currentCount = 0;
                  m_mutex.unlock();
                }

                // 只有当所有进度条都完成时才关闭悬浮窗
                if (currentCount <= 0) {
                  closeFloatingWindow();
                }
            });
        }
    });
    timer->start(stepMs);
}