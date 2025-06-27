#include "index.h"
#include <QDebug>
#include <QScreen>
#include <QApplication>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSizePolicy>
#include <QtGlobal>
#include <QPropertyAnimation>
#include <QEvent>
#include <QSpacerItem>
#include <QPushButton>

Index::Index(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("匝道口综合管控平台");
    setStyleSheet("background-color: #0f214f;");

    // 获取主屏幕信息
    QScreen *primaryScreen = QApplication::primaryScreen();
    QRect screenGeometry = primaryScreen->geometry();

    // 计算最小尺寸（屏幕短边分辨率的70%）
    int minEdge = qMin(screenGeometry.width(), screenGeometry.height()) * 0.7;
    int minWidth = static_cast<int>(minEdge * 16.0 / 9.0);
    int minHeight = minEdge;
    setMinimumSize(minWidth, minHeight);

    // 计算初始尺寸（屏幕分辨率的80%）
    int defaultEdge = qMin(screenGeometry.width(), screenGeometry.height()) * 0.8;
    int defaultWidth = static_cast<int>(defaultEdge * 16.0 / 9.0);
    int defaultHeight = defaultEdge;

    // 设置初始大小
    resize(defaultWidth, defaultHeight);

    // 窗口设置为最大化
    setWindowState(Qt::WindowMaximized);

    // 创建控件
    titleLabel = new QLabel("匝道口综合管控平台", this);
    managerButton = new QPushButton("管理页面", this);

    // 创建退出系统按钮
    QPushButton *exitButton = new QPushButton("退出系统", this);

    // ===================================
    // 设置按钮样式
    // ===================================
    // 管理页面按钮样式（绿色）
    QString managerButtonStyle = "QPushButton {"
                                 "    background-color: #2ecc71;" // 亮绿色
                                 "    color: white;"
                                 "    border: none;"
                                 "    padding: 8px 15px;"
                                 "    font-size: 16px;"
                                 "    border-radius: 8px;"
                                 "}"
                                 "QPushButton:hover {"
                                 "    background-color: #27ae60;" // 稍深绿
                                 "}"
                                 "QPushButton:pressed {"
                                 "    background-color: #219653;" // 深绿
                                 "}";

    managerButton->setStyleSheet(managerButtonStyle);

    // 退出系统按钮样式（红色）
    QString exitButtonStyle = "QPushButton {"
                              "    background-color: #e74c3c;" // 红色背景
                              "    color: white;"
                              "    border: none;"
                              "    padding: 8px 15px;"
                              "    font-size: 16px;"
                              "    border-radius: 8px;"
                              "}"
                              "QPushButton:hover {"
                              "    background-color: #c0392b;" // 深红色悬停效果
                              "}"
                              "QPushButton:pressed {"
                              "    background-color: #922b21;" // 按下效果
                              "}";

    exitButton->setStyleSheet(exitButtonStyle);

    // 设置标题样式
    titleLabel->setStyleSheet("color: white; font-size: 24px; font-weight: bold;");
    titleLabel->setAlignment(Qt::AlignCenter);

    // 设置标题高度为字体高度的2倍
    QFontMetrics fm(titleLabel->font());
    int fontSize = fm.height();
    int titleHeight = fontSize * 2;
    titleLabel->setFixedHeight(titleHeight);

    // 设置通用边框样式
    QString borderStyle = "border: 1px solid #2c3c76;";

    // ================================
    // 创建多层嵌套布局
    // ================================

    // 第一层：主垂直布局（2行）
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    // 窗口整体边距：顶部0，底部0，左右各10px
    mainLayout->setContentsMargins(10, 0, 10, 0);

    // 添加标题行
    mainLayout->addWidget(titleLabel);
    mainLayout->addSpacing(10); // 标题下增加10px间距

    // 第二层：内容水平布局（3列）
    QWidget *contentContainer = new QWidget(this);
    contentContainer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    QHBoxLayout *contentLayout = new QHBoxLayout(contentContainer);

    // 设置第二层布局间距
    contentLayout->setSpacing(10); // 列间距10px
    contentLayout->setContentsMargins(0, 0, 0, 0); // 清除内边距

    // 添加左右弹性空间确保居中
    contentLayout->addItem(new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum));

    // 第三层：左侧垂直布局（4行）
    QWidget *leftContainer = new QWidget(contentContainer);
    leftContainer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    QVBoxLayout *leftLayout = new QVBoxLayout(leftContainer);

    // 设置第三层左侧布局行间距
    leftLayout->setSpacing(10); // 行间距10px
    leftLayout->setContentsMargins(0, 0, 0, 0); // 清除内边距

    // 添加4个格子 - 添加边框无背景
    for(int i = 0; i < 4; i++) {
        QWidget *cell = new QWidget(leftContainer);
        cell->setStyleSheet(borderStyle); // 只设置边框
        leftLayout->addWidget(cell, 1); // 平均分配高度
    }

    contentLayout->addWidget(leftContainer, 15); // 占15%宽度

    // 第三层：中间垂直布局（现在为空）
    QWidget *centerContainer = new QWidget(contentContainer);
    centerContainer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    centerContainer->setStyleSheet(borderStyle); // 设置边框

    contentLayout->addWidget(centerContainer, 70); // 占70%宽度

    // 第三层：右侧垂直布局（3行）
    QWidget *rightContainer = new QWidget(contentContainer);
    rightContainer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    QVBoxLayout *rightLayout = new QVBoxLayout(rightContainer);

    // 设置第三层右侧布局行间距
    rightLayout->setSpacing(10); // 行间距10px
    rightLayout->setContentsMargins(0, 0, 0, 0); // 清除内边距

    // 添加3个格子 - 添加边框无背景
    for(int i = 0; i < 2; i++) {
        QWidget *cell = new QWidget(rightContainer);
        cell->setStyleSheet(borderStyle); // 只设置边框
        if(i == 0) {
            rightLayout->addWidget(cell, 6); // 第一行占60%
        } else {
            rightLayout->addWidget(cell, 3); // 第二行占30%
        }
    }

    // 第三行占10% - 改为水平布局容纳两个按钮
    QWidget *buttonRow = new QWidget(rightContainer);
    rightLayout->addWidget(buttonRow, 1); // 拉伸因子1 (10%)

    // 第三行按钮布局
    QHBoxLayout *buttonRowLayout = new QHBoxLayout(buttonRow);
    buttonRowLayout->setSpacing(10); // 按钮间距10px
    buttonRowLayout->setContentsMargins(0, 0, 0, 0); // 无内边距

    // 添加管理页面按钮
    buttonRowLayout->addWidget(managerButton);

    // 添加退出系统按钮
    buttonRowLayout->addWidget(exitButton);

    contentLayout->addWidget(rightContainer, 15); // 占15%宽度

    // 添加右侧弹性空间确保居中
    contentLayout->addItem(new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum));

    mainLayout->addWidget(contentContainer, 1); // 占剩余空间

    // ================================
    // 连接信号和槽
    // ================================
    connect(managerButton, &QPushButton::clicked, this, &Index::onManagerButtonClicked);
    connect(exitButton, &QPushButton::clicked, this, &Index::onExitButtonClicked);
}

Index::~Index()
{
}

void Index::onManagerButtonClicked()
{
    qDebug() << "管理页面按钮被点击";
    Manager *managerWindow = new Manager();
    managerWindow->show();
    close();
}

void Index::onExitButtonClicked()
{
    qDebug() << "退出系统按钮被点击";
    // Widget *widgetWindow = new Widget();
    // widgetWindow->show();
    close();
}
