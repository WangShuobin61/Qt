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
    QRect screenGeometry = QApplication::primaryScreen()->geometry();
    resize(screenGeometry.size());
    setMinimumSize(screenGeometry.size());
    setStyleSheet("background-color: #0f214f;");

    // 创建控件
    titleLabel = new QLabel("匝道口综合管控平台", this);
    mapButton = new QPushButton("查看地图", this);
    deviceButton = new QPushButton("设备管理", this);
    managerButton = new QPushButton("管理页面", this); // 移动到右侧容器

    // 创建退出系统按钮（红色）
    QPushButton *exitButton = new QPushButton("退出系统", this);

    // 设置标题样式 - 修改字体大小和高度
    titleLabel->setStyleSheet("color: white; font-size: 24px; font-weight: bold;");
    titleLabel->setAlignment(Qt::AlignCenter);

    // 设置标题高度为字体高度的2倍
    QFontMetrics fm(titleLabel->font());
    int fontSize = fm.height(); // 获取实际字体高度
    int titleHeight = fontSize * 2;
    titleLabel->setFixedHeight(titleHeight);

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

    // 添加4个不同颜色的格子 - 平均高度各占25%
    QStringList leftColors = {"#FF6B6B", "#FFD166", "#06D6A0", "#118AB2"};
    for(int i = 0; i < 4; i++) {
        QWidget *cell = new QWidget(leftContainer);
        cell->setStyleSheet(QString("background-color: %1; border-radius: 8px;").arg(leftColors[i]));

        // 设置拉伸因子为1，确保平均分配高度
        leftLayout->addWidget(cell, 1); // 拉伸因子1 (每个占25%)
    }

    contentLayout->addWidget(leftContainer, 15); // 占15%宽度

    // 第三层：中间垂直布局（放置按钮，但管理页面按钮已移除）
    QWidget *centerContainer = new QWidget(contentContainer);
    QVBoxLayout *centerLayout = new QVBoxLayout(centerContainer);

    // 设置中间布局间距
    centerLayout->setSpacing(20); // 按钮间距20px
    centerLayout->setContentsMargins(20, 20, 20, 20); // 按钮区域保留内边距

    // 添加按钮到中间布局（管理页面按钮已移除）
    centerLayout->addStretch(1); // 顶部弹性空间
    centerLayout->addWidget(mapButton);
    centerLayout->addWidget(deviceButton);
    centerLayout->addStretch(1); // 底部弹性空间

    contentLayout->addWidget(centerContainer, 70); // 占70%宽度

    // 第三层：右侧垂直布局（3行）
    QWidget *rightContainer = new QWidget(contentContainer);
    rightContainer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    QVBoxLayout *rightLayout = new QVBoxLayout(rightContainer);

    // 设置第三层右侧布局行间距
    rightLayout->setSpacing(10); // 行间距10px
    rightLayout->setContentsMargins(0, 0, 0, 0); // 清除内边距

    // 添加3个不同高度的格子 - 按比例分配高度
    QStringList rightColors = {"#9B5DE5", "#F15BB5", "#00BBF9"};

    // 第一行占60%
    QWidget *rightCell1 = new QWidget(rightContainer);
    rightCell1->setStyleSheet(QString("background-color: %1; border-radius: 8px;").arg(rightColors[0]));
    rightLayout->addWidget(rightCell1, 6); // 拉伸因子6 (60%)

    // 第二行占30%
    QWidget *rightCell2 = new QWidget(rightContainer);
    rightCell2->setStyleSheet(QString("background-color: %1; border-radius: 8px;").arg(rightColors[1]));
    rightLayout->addWidget(rightCell2, 3); // 拉伸因子3 (30%)

    // 第三行占10% - 改为水平布局容纳两个按钮
    QWidget *buttonRow = new QWidget(rightContainer);
    QHBoxLayout *buttonRowLayout = new QHBoxLayout(buttonRow);
    buttonRowLayout->setSpacing(10); // 按钮间距10px
    buttonRowLayout->setContentsMargins(0, 0, 0, 0); // 无内边距

    // 添加管理页面按钮
    managerButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    buttonRowLayout->addWidget(managerButton);

    // 添加退出系统按钮（红色）
    exitButton->setStyleSheet(
        "QPushButton {"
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
        "}"
        );
    exitButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    buttonRowLayout->addWidget(exitButton);

    rightLayout->addWidget(buttonRow, 1); // 拉伸因子1 (10%)

    contentLayout->addWidget(rightContainer, 15); // 占15%宽度

    // 添加右侧弹性空间确保居中
    contentLayout->addItem(new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum));

    mainLayout->addWidget(contentContainer, 1); // 占剩余空间

    // ================================
    // 连接信号和槽
    // ================================
    connect(mapButton, &QPushButton::clicked, this, &Index::onMapButtonClicked);
    connect(deviceButton, &QPushButton::clicked, this, &Index::onDeviceButtonClicked);
    connect(managerButton, &QPushButton::clicked, this, &Index::onManagerButtonClicked);
    connect(exitButton, &QPushButton::clicked, this, &Index::onExitButtonClicked);
}

Index::~Index()
{
}

void Index::onMapButtonClicked()
{
    qDebug() << "查看地图按钮被点击";
}

void Index::onDeviceButtonClicked()
{
    qDebug() << "设备管理按钮被点击";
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
