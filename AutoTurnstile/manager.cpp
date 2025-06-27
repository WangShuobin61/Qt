#include "manager.h"
#include <QDebug>
#include <QHeaderView>
#include <QScreen>
#include <QApplication>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSizePolicy>
#include <QtGlobal>
#include <QPropertyAnimation>
#include <QEvent>

Manager::Manager(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("门禁系统 - 管理页面");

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
    titleLabel = new QLabel("用户管理", this);
    userTable = new QTableWidget(10, 4, this); // 10行4列
    addButton = new QPushButton("添加用户", this);
    deleteButton = new QPushButton("删除用户", this);
    modifyButton = new QPushButton("修改用户", this);

    // 设置标签样式
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold;");

    // 设置表格表头
    QStringList headers;
    headers << "用户ID" << "用户名" << "权限等级" << "状态";
    userTable->setHorizontalHeaderLabels(headers);
    userTable->horizontalHeader()->setStretchLastSection(true);

    // 创建布局
    mainLayout = new QVBoxLayout(this);
    buttonLayout = new QHBoxLayout;

    // 添加控件到布局
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(deleteButton);
    buttonLayout->addWidget(modifyButton);

    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(userTable);
    mainLayout->addLayout(buttonLayout);

    // 设置布局间距
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    // 连接信号和槽
    connect(addButton, &QPushButton::clicked, this, &Manager::onAddButtonClicked);
    connect(deleteButton, &QPushButton::clicked, this, &Manager::onDeleteButtonClicked);
    connect(modifyButton, &QPushButton::clicked, this, &Manager::onModifyButtonClicked);
}

Manager::~Manager()
{
}

void Manager::onAddButtonClicked()
{
    qDebug() << "添加用户按钮被点击";
    // 这里可以添加添加用户的逻辑
}

void Manager::onDeleteButtonClicked()
{
    qDebug() << "删除用户按钮被点击";
    // 这里可以添加删除用户的逻辑
}

void Manager::onModifyButtonClicked()
{
    qDebug() << "修改用户按钮被点击";
    // 这里可以添加修改用户的逻辑
}
