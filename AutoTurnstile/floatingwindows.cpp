#include "floatingwindows.h"
#include "index.h"
#include <QDebug>
#include <QTimer>
#include <QProgressBar>

FloatingWindows::FloatingWindows(Index *parent) : QObject(parent), m_parent(parent), m_floatingWindow(nullptr), m_floatingLayout(nullptr)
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
        m_floatingWindow->setStyleSheet("background-color: rgba(24, 35, 79, 0.8); border: 1px solid #2c3c76; border-radius: 5px;");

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

        // 添加关闭按钮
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
        m_floatingWindow->hide();
        delete m_floatingWindow;
        m_floatingWindow = nullptr;
        m_floatingLayout = nullptr; // 将布局指针也设置为nullptr
    }
}