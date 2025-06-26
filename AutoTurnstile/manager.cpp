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
