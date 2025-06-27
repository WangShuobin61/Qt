// manager.cpp
#include "manager.h"
#include "index.h"
#include <QDebug>
#include <QHeaderView>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QTimer>

Manager::Manager(QWidget *parent)
    : BaseWindow(parent)
{
    setWindowTitle("门禁系统 - 管理页面");
    setWindowSizeAndPosition(true); // 确保调用窗口设置方法
    setupUI();
}

void Manager::setupUI()
{
    // 创建顶部标题标签
    titleLabel = createTitleLabel("管理界面", 24, 2);

    // 创建主垂直布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(10, 0, 10, 0);

    // 添加标题行
    mainLayout->addSpacing(10);
    mainLayout->addWidget(titleLabel);
    mainLayout->addSpacing(10);

    // 创建内容水平布局
    QWidget *contentContainer = new QWidget(this);
    contentContainer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    QHBoxLayout *contentLayout = new QHBoxLayout(contentContainer);
    contentLayout->setSpacing(10);
    contentLayout->setContentsMargins(0, 0, 0, 0);

    // 左侧容器（占10%）
    QWidget *leftContainer = new QWidget(contentContainer);
    leftContainer->setStyleSheet("border: 1px solid #465691;");
    QVBoxLayout *leftLayout = new QVBoxLayout(leftContainer);
    leftLayout->setSpacing(10);
    leftLayout->setContentsMargins(10, 10, 10, 10);

    // 添加菜单项
    QStringList menuTitles = {"设备管理", "管控记录", "事故记录", "故障记录", "关于"};
    for (const QString &title : menuTitles) {
        QLabel *menuItem = new QLabel(title, leftContainer);
        menuItem->setStyleSheet("QLabel {"
                                "    color: white;"
                                "    font-size: 16px;"
                                "    background: transparent;"
                                "    padding: 5px;"
                                "}"
                                "QLabel:hover {"
                                "    background-color: #465691;"
                                "    border-radius: 4px;"
                                "}");
        menuItem->setAlignment(Qt::AlignCenter);
        menuItem->setFixedHeight(30);
        menuItem->setCursor(Qt::PointingHandCursor);
        menuItem->installEventFilter(this);
        menuItems.append(menuItem);
        leftLayout->addWidget(menuItem);
    }

    // 添加弹性空间
    leftLayout->addStretch(1);

    // 添加返回按钮
    backButton = new QPushButton("返回", leftContainer);
    backButton->setStyleSheet("QPushButton {"
                              "    background-color: #1fa060;"
                              "    color: white;"
                              "    border: none;"
                              "    padding: 8px 15px;"
                              "    font-size: 16px;"
                              "    border-radius: 8px;"
                              "}"
                              "QPushButton:hover {"
                              "    background-color: #1a8550;"
                              "}"
                              "QPushButton:pressed {"
                              "    background-color: #209059;"
                              "}");
    backButton->setFixedHeight(40);
    leftLayout->addWidget(backButton);

    contentLayout->addWidget(leftContainer, 1); // 占10%宽度

    // 右侧容器（占90%）
    QWidget *rightContainer = new QWidget(contentContainer);
    QVBoxLayout *rightLayout = new QVBoxLayout(rightContainer);
    rightLayout->setSpacing(10);
    rightLayout->setContentsMargins(0, 0, 0, 0);

    // 标题操作容器
    QWidget *titleActionContainer = new QWidget(rightContainer);
    titleActionContainer->setStyleSheet("border: 1px solid #465691;");
    QHBoxLayout *titleActionLayout = new QHBoxLayout(titleActionContainer);
    titleActionLayout->setSpacing(10);
    titleActionLayout->setContentsMargins(0, 0, 0, 0);

    // 左侧列（占25%）
    QWidget *leftActionCol = new QWidget(titleActionContainer);
    leftActionCol->setStyleSheet("background-color: transparent;");
    titleActionLayout->addWidget(leftActionCol, 1);

    // 右侧列（占75%）
    QWidget *rightActionCol = new QWidget(titleActionContainer);
    rightActionCol->setStyleSheet("background-color: transparent;");
    titleActionLayout->addWidget(rightActionCol, 3);

    rightLayout->addWidget(titleActionContainer, 1); // 占50%高度

    // 表格容器
    QWidget *tableContainer = new QWidget(rightContainer);
    tableContainer->setStyleSheet("border: 1px solid #465691;");
    QVBoxLayout *tableLayout = new QVBoxLayout(tableContainer);
    tableLayout->setContentsMargins(10, 10, 10, 10);

    // 创建表格
    QTableWidget *userTable = new QTableWidget(10, 4, tableContainer);
    userTable->setStyleSheet("QTableWidget {"
                             "    background-color: white;"
                             "    border: none;"
                             "    gridline-color: #d0d0d0;"
                             "}"
                             "QHeaderView::section {"
                             "    background-color: #2a4d9e;"
                             "    color: white;"
                             "    padding: 5px;"
                             "}");

    // 设置表格表头
    QStringList headers = {"用户ID", "用户名", "权限等级", "状态"};
    userTable->setHorizontalHeaderLabels(headers);
    userTable->horizontalHeader()->setStretchLastSection(true);
    userTable->setSizeAdjustPolicy(QTableWidget::AdjustToContents);
    userTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    tableLayout->addWidget(userTable);
    rightLayout->addWidget(tableContainer, 1); // 占50%高度

    contentLayout->addWidget(rightContainer, 9); // 占90%宽度
    mainLayout->addWidget(contentContainer, 1); // 占剩余空间

    // 为返回按钮设置动画
    setupButtonAnimation(backButton);

    // 连接信号和槽
    connect(backButton, &QPushButton::clicked, this, &Manager::onBackButtonClicked);
}

bool Manager::eventFilter(QObject *obj, QEvent *event)
{
    // 处理菜单项点击事件
    if (event->type() == QEvent::MouseButtonPress) {
        if (QLabel *label = qobject_cast<QLabel*>(obj)) {
            if (menuItems.contains(label)) {
                qDebug() << label->text() << "菜单项被点击";
                return true;
            }
        }
    }

    // 其他事件交给基类处理
    return BaseWindow::eventFilter(obj, event);
}

void Manager::onBackButtonClicked()
{
    qDebug() << "返回首页按钮被点击";
    Index *indexWindow = new Index();
    indexWindow->show();
    close();
}
