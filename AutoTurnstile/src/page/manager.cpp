// manager.cpp
#include "manager.h"
#include "basewindow.h"
#include "index.h"
#include "database.h"
#include "map.h"
#include "turnstile.h"
#include "controllog.h"
#include "control_records.h"
#include <QDebug>

Manager::Manager(QWidget *parent)
    : BaseWindow(parent)
{
    setWindowTitle("门禁系统 - 管理页面");
    setWindowSizeAndPosition(true); // 确保调用窗口设置方法
    setupUI();
}

//作用：加载数据库中的设备数据到设备表格
void Manager::loadDeviceData() {
    database db;
    if(db.initDatabase()) {
        QList<QStringList> devices = db.getDevices();//获取设备数据
        userTable->setRowCount(0);

        for(const QStringList &row : devices) {
            int currentRow = userTable->rowCount();
            userTable->insertRow(currentRow);

            for(int col=0; col<row.size(); col++) {//遍历设备数据
                QTableWidgetItem *item = new QTableWidgetItem(row[col]);
                item->setTextAlignment(Qt::AlignCenter);
                userTable->setItem(currentRow, col, item);
            }
        }
        
        // 设置所有列自动适应内容和标题宽度
        userTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
        userTable->setSizeAdjustPolicy(QTableWidget::AdjustToContents);
        
        // 延迟执行宽度调整，确保内容自适应完成
        QTimer::singleShot(100, this, [this]() {
            // 先将调整模式改为固定，避免自动调整覆盖手动设置
            userTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
            
            // 为每列增加50px宽度
            for (int i = 0; i < userTable->columnCount(); ++i) {
                int currentWidth = userTable->columnWidth(i);
                userTable->setColumnWidth(i, currentWidth + 20);
            }
            
            // 最后将调整模式改为交互式，允许用户手动调整
            userTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
        });
    }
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
    // QStringList menuTitles = {"设备管理", "管控记录", "事故记录", "故障记录", "关于"};
    QStringList menuTitles = {"设备管理", "管控记录", "关于"};
    for (const QString &title : menuTitles) {
        QLabel *menuItem = new QLabel(title, leftContainer);
        menuItem->setStyleSheet("QLabel {"
                                "    color: white;"
                                //"    border: 1px solid #0f214f;"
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
    rightContainer = new QWidget(contentContainer);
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
    // 在标题操作容器中添加表单
    QWidget *leftActionCol = new QWidget(titleActionContainer);
    QVBoxLayout *formLayout = new QVBoxLayout(leftActionCol);
    formLayout->setContentsMargins(10, 10, 10, 10);

    // 表单标题
    QLabel *addDeviceLabel = new QLabel("添加设备", leftActionCol);
    addDeviceLabel->setStyleSheet("font-size: 18px; color: #2a4d9e; font-weight: bold;");
    formLayout->addWidget(addDeviceLabel);

    // 创建输入字段
    QLineEdit *deviceCode = new QLineEdit();
    QLineEdit *deviceName = new QLineEdit();
    QLineEdit *geoLocation = new QLineEdit();
    QLineEdit *deviceIP = new QLineEdit();
    // deviceIP->setInputMask("000.000.000.000");
    deviceIP->setValidator(new QRegularExpressionValidator(QRegularExpression("^((25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\\.){3}(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$"), this));
    QSpinBox *devicePort = new QSpinBox();
    devicePort->setRange(1, 65535);
    QLineEdit *videoIP = new QLineEdit();
    //videoIP->setInputMask("000.000.000.000");
    videoIP->setValidator(new QRegularExpressionValidator(QRegularExpression("^((25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\\.){3}(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$"), this));
    QSpinBox *videoPort = new QSpinBox();
    videoPort->setRange(1, 65535);
    QLineEdit *remarks = new QLineEdit();

    // 添加字段到布局
    QStringList labels = {"设备编码","设备名称", "相对位置", "设备IP", "设备端口", "视频IP", "视频端口", "备注"};
    QList<QWidget*> fields = {deviceCode, deviceName, geoLocation, deviceIP, devicePort, videoIP, videoPort, remarks};

    for(int i=0; i<labels.size(); i++) {
        // 调整表单布局为水平排列
        QHBoxLayout *rowLayout = new QHBoxLayout();
        rowLayout->addWidget(new QLabel(labels[i]));
        rowLayout->addWidget(fields[i]);
        // 设置表单项固定高度
        // 修正布局高度设置方式
        rowLayout->setContentsMargins(0, 0, 0, 0);
        rowLayout->setSpacing(5);

        // 为表单项控件设置固定高度
        fields[i]->setMinimumHeight(24);
        fields[i]->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        formLayout->addLayout(rowLayout);

        // 统一设置控件样式
        QString commonStyle = "QFrame, QLabel, QLineEdit, QSpinBox, QTextEdit, QPushButton {"
                              "    border: 1px solid #0f214f;"
                              "    border-radius: 3px;"
                              "    padding: 2px;"
                              "    min-height: 12px;"
                              "}";

        leftActionCol->setStyleSheet(commonStyle +
                                     "QLabel { color: #8f9bb3; min-width: 80px; }"
                                     "QLineEdit, QSpinBox { background: #1a2b5a; color: white; }"
                                     "QTextEdit { min-height: 60px; }");
    }

    // 在表单字段后添加弹性空间
    formLayout->addStretch(1);

    // 提交按钮
    // 创建按钮容器
    QWidget *buttonContainer = new QWidget();
    buttonContainer->setStyleSheet("border: 1px solid #0f214f; border-radius: 4px;");
    QHBoxLayout *buttonLayout = new QHBoxLayout(buttonContainer);
    buttonLayout->setContentsMargins(0, 0, 0, 0);
    buttonLayout->setSpacing(10);

    // 提交按钮
    QPushButton *submitButton = new QPushButton("提交");
    submitButton->setStyleSheet("QPushButton { background-color: #1fa060; color: white; padding: 8px 15px; border-radius: 4px; }"
                                "QPushButton:hover { background-color: #1a8550; }");
    // 删除按钮
    QPushButton *deleteButton = new QPushButton("删除");
    deleteButton->setStyleSheet("QPushButton { background-color: #e74c3c; color: white; padding: 8px 15px; border-radius: 4px; }"
                                "QPushButton:hover { background-color: #c0392b; }");

    buttonLayout->addWidget(submitButton);
    buttonLayout->addWidget(deleteButton);
    formLayout->addWidget(buttonContainer);

    // 连接删除按钮信号
    connect(deleteButton, &QPushButton::clicked, [=]() {
        database db;
        if(db.initDatabase()) {
            bool success = db.deleteDevice(deviceCode->text().toInt());
            if(success) {
                qDebug() << "设备删除成功";
                ControlLog::writeLog("[admin]", "设备编号为 " + deviceCode->text() + " 名称为" + deviceName->text() + " 的设备被删除，其它信息：相对位置 " + geoLocation->text() + " 设备IP " + deviceIP->text() + " 设备端口 " + devicePort->text() + " 视频IP " + videoIP->text() + " 视频端口 " + videoPort->text() + " 备注 " + remarks->text(), 2);
                loadDeviceData();
                deviceCode->clear();
                deviceName->clear();
                //清除所有实例
                turnstile::deleteAllInstances();
                //加载数据库数据，重新实例化对象
                auto devices = turnstile::loadFromDatabase();
                qDebug() << "已加载设备数量:" << devices.size();
            }
        }
    });

    // 提交按钮样式调整
    submitButton->setFixedHeight(32);

    // 连接信号槽
    connect(submitButton, &QPushButton::clicked, [=]() {
        database db;  // 改为局部变量避免静态对象生命周期问题
        if(db.initDatabase()) {
            bool success = db.insertDevice(
                deviceCode->text(),
                deviceName->text(),
                geoLocation->text(),
                deviceIP->text(),
                devicePort->value(),
                videoIP->text(),
                videoPort->value(),
                remarks->text()
                );

            if(success) {
                qDebug() << "设备信息已成功保存至数据库";
                loadDeviceData();  // 刷新表格数据
                // 清空表单字段
                deviceCode->clear(),
                deviceName->clear();
                geoLocation->clear();
                deviceIP->clear();
                devicePort->clear();
                videoIP->clear();
                videoPort->clear();
                remarks->clear();
                //清除所有实例
                turnstile::deleteAllInstances();
                //加载数据库数据，重新实例化对象
                auto devices = turnstile::loadFromDatabase();
                qDebug() << "已加载设备数量:" << devices.size();
                ControlLog::writeLog("system", "已加载设备数量: " + QString::number(devices.size()), 0);
            }
        } else {
            qDebug() << "数据库初始化失败";
            ControlLog::writeLog("system", "数据库初始化失败", 2);
        }
    });
    leftActionCol->setStyleSheet("background-color: transparent;");
    titleActionLayout->addWidget(leftActionCol, 1);

    // 右侧列（占75%）
    QWidget *rightActionCol = new QWidget(titleActionContainer);

    QVBoxLayout *mapLayout = new QVBoxLayout(rightActionCol);
    Map *mapWidget = new Map(rightActionCol);
    //mapWidget->setMinimumSize(800, 600);
    mapWidget->scale(0.5, 0.5);
    //mapWidget->centerOn(mapWidget->mapToScene(mapWidget->viewport()->rect().center()) + QPointF(700,-260));
    mapLayout->addWidget(mapWidget);

    rightActionCol->setStyleSheet("background-color: transparent;");
    titleActionLayout->addWidget(rightActionCol, 3);

    rightLayout->addWidget(titleActionContainer, 1); // 占50%高度

    // 表格容器
    QWidget *tableContainer = new QWidget(rightContainer);
    tableContainer->setStyleSheet("border: 1px solid #465691;");
    QVBoxLayout *tableLayout = new QVBoxLayout(tableContainer);
    tableLayout->setContentsMargins(10, 10, 10, 10);

    // 先获取数据库的字段数量
    int devices_sum = 0;
    database db;
    if(db.initDatabase()) {
        // 执行一个简单查询来获取表结构信息
        QSqlQuery query("PRAGMA table_info(devices)");
        while (query.next()) {
            devices_sum++;
        }
    }
    
    // 创建表格
    userTable = new QTableWidget(0, devices_sum, tableContainer);  // 使用动态获取的字段数量作为列数
    userTable->setStyleSheet("QTableWidget {"
                             "    background-color: white;"
                             "    color: black;"
                             "    border: none;"
                             "    gridline-color: #d0d0d0;"
                             "}"
                             "QHeaderView::section {"
                             "    background-color: #2a4d9e;"
                             "    color: white;"
                             "    padding: 5px;"
                             "}");

    // 设置表格表头
    QStringList headers = {"设备编码", "设备名称", "相对位置", "设备IP", "设备端口",
                           "视频IP", "视频端口", "备注", "创建时间", "天气", "温度(℃)", "湿度(%)", "风速(m/s)", "风向", "能见度(m)", "降雨量(mm/h)", "闸门状态", "灯光状态", "喇叭状态", "车流量(每小时)", "最近传感器数据更新"};
    
    // 确保表头数量不超过列数
    if (headers.size() > devices_sum) {
        headers = headers.mid(0, devices_sum);
    }
    userTable->setHorizontalHeaderLabels(headers);

    tableLayout->addWidget(userTable);
    rightLayout->addWidget(tableContainer, 1); // 占50%高度

    // 延迟加载数据确保UI初始化完成
    QTimer::singleShot(0, this, &Manager::loadDeviceData);

    contentLayout->addWidget(rightContainer, 9); 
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
                
                // 处理管控记录菜单项点击
                if (label->text() == "管控记录") {
                    ControlRecords *controlRecords = new ControlRecords(this);
                    controlRecords->showControlRecordsWindow(rightContainer);
                    // 将controlRecords对象设置为窗口的子对象，确保内存管理
                    controlRecords->setParent(this);
                }
                // 处理导出菜单项点击
                else if (label->text() == "关于") {
                    QMessageBox::information(nullptr, "关于", "智能闸机综合管控平台：\n版本：V1.6.0_Bata\n开发：北京精艺维卓科技有限公司    \n日期：2025-09-14");
                }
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


