#include "index.h"
#include <QDebug>

Index::Index(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("门禁系统 - 首页");

    // 创建控件
    titleLabel = new QLabel("欢迎使用门禁系统", this);
    mapButton = new QPushButton("查看地图", this);
    deviceButton = new QPushButton("设备管理", this);
    managerButton = new QPushButton("管理页面", this);

    // 设置标签样式
    titleLabel->setStyleSheet("font-size: 20px; font-weight: bold;");

    // 创建布局
    mainLayout = new QVBoxLayout(this);

    // 添加控件到布局
    mainLayout->addWidget(titleLabel, 0, Qt::AlignCenter);
    mainLayout->addSpacing(30);
    mainLayout->addWidget(mapButton);
    mainLayout->addWidget(deviceButton);
    mainLayout->addWidget(managerButton);

    // 设置布局间距
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(50, 50, 50, 50);

    // 连接信号和槽
    connect(mapButton, &QPushButton::clicked, this, &Index::onMapButtonClicked);
    connect(deviceButton, &QPushButton::clicked, this, &Index::onDeviceButtonClicked);
    connect(managerButton, &QPushButton::clicked, this, &Index::onManagerButtonClicked);
}

Index::~Index()
{
}

void Index::onMapButtonClicked()
{
    qDebug() << "查看地图按钮被点击";
    // 这里可以添加显示地图的逻辑
}

void Index::onDeviceButtonClicked()
{
    qDebug() << "设备管理按钮被点击";
    // 这里可以添加设备管理的逻辑
}

void Index::onManagerButtonClicked()
{
    qDebug() << "管理页面按钮被点击";
    // 跳转到管理页面的逻辑
    // 创建并显示首页窗口

    Manager *managerWindow = new Manager();
    managerWindow->show();

    close();
}
