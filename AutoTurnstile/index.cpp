#include "index.h"
#include "manager.h"
#include "map.h"
#include "networker.h"
#include "weather.h"
#include "controllog.h"
#include "floatingwindows.h"
#include "database.h"
#include "HCNetSDK.h"
#include <plaympeg4.h>
#include <DecodeCardSdk.h>
#include <datatype.h>
#include "mvcamera.h"
#include <QGroupBox>
#include <QPushButton>
#include <QDebug>
#include <algorithm>
#include <QDateTime>
#include <QRegularExpression>
#include <QString>
#include <qlogging.h>

Index::Index(QWidget *parent) : BaseWindow(parent), readLogThread(nullptr), m_floatingWindows(new FloatingWindows(this))
{
    setWindowTitle("匝道口综合管控平台");
    setWindowSizeAndPosition(true); // 设置窗口大小并最大化
    // 清除所有实例
    turnstile::deleteAllInstances();
    // 加载数据库数据，重新实例化对象
    devices = turnstile::loadFromDatabase();
    qDebug() << "已加载设备数量:" << devices.size();
    ControlLog::writeLog("system", "已加载设备数量:" + QString::number(devices.size()), 0);
    setupUI();
    readLogThread = new LoopThread(this);
    readLogThread->setObjectName("readLog");
    connect(readLogThread, &LoopThread::logUpdated, this, &Index::onLogUpdated);
    readLogThread->startThread();
}

Index::DeviceInfo Index::getDeviceInfoByID(const QString &deviceID) {
  DeviceInfo info;
  turnstile *device = devices.value(deviceID, nullptr);
  QString originalName = device ? device->deviceName() : "未知设备";
  info.deviceName = originalName.length() > 11 ? originalName.left(11) + "..." : originalName;
  info.deviceCode = device ? device->deviceCode() : "未知编码";
  info.position = device ? QString("%1,%2").arg(device->x()).arg(device->y()) : "未知位置";
  info.deviceAddress = device ? QString("%1:%2").arg(device->deviceIP()).arg(device->devicePort()) : "未知地址";
  info.videoAddress = device ? QString("%1:%2").arg(device->videoIP()).arg(device->videoPort()) : "未知视频地址";
  QString originalRemark = (device && !device->remark().isEmpty()) ? device->remark() : "无备注";
  info.remark = originalRemark.length() > 11 ? originalRemark.left(11) + "..." : originalRemark;
  info.creationTime = device ? device->creationTime().toString("yyyy-MM-dd hh:mm:ss") : "未知时间";
  info.temperature = device ? (device->temperature().isEmpty() ? "(获取失败)" : (device->temperature() == "0" ? "(无数据)" : device->temperature())) : "(获取失败)";
  info.humidity = device ? (device->humidity().isEmpty() ? "(获取失败)" : (device->humidity() == "0" ? "(无数据)" : device->humidity())) : "(无数据)";
  info.windSpeed = device && !device->windSpeed().isEmpty() ? device->windSpeed() : "(无数据)";
  info.windDirection = device && !device->windDirection().isEmpty() ? device->windDirection() : "(无数据)";
  info.visibility = device ? (device->visibility().isEmpty() ? "获取失败" : (device->visibility() == "0" ? "(无数据)" : device->visibility())) : "(无数据)";
  info.rainfall = device && !device->rainfall().isEmpty() ? device->rainfall() : "(无数据)";
  info.gateStatus = device && !device->gateStatus().isEmpty() ? device->gateStatus() : "(无数据)";
  info.lightStatus = device && !device->lightStatus().isEmpty() ? device->lightStatus() : "(无数据)";
  info.speakerStatus = device && !device->speakerStatus().isEmpty() ? device->speakerStatus() : "(无数据)";
  info.enterCar = device && !device->enterCar().isEmpty() ? device->enterCar() : "(无数据)";
  return info;
}

void Index::setupUI() {
  // 创建顶部标题标签
  titleLabel = createTitleLabel("匝道口综合管控平台", 24, 2);

  // 创建主垂直布局
  QVBoxLayout *mainLayout = new QVBoxLayout(this);
  mainLayout->setSpacing(0);
  mainLayout->setContentsMargins(10, 0, 10, 0);

  // 添加标题行
  mainLayout->addSpacing(10);
  mainLayout->addWidget(titleLabel);
  mainLayout->addSpacing(10);

  // 第二层：内容水平布局
  QWidget *contentContainer = new QWidget(this);
  contentContainer->setSizePolicy(QSizePolicy::Expanding,
                                  QSizePolicy::Expanding);
  QHBoxLayout *contentLayout = new QHBoxLayout(contentContainer);
  contentLayout->setSpacing(10);
  contentLayout->setContentsMargins(0, 0, 0, 0);

  // 添加左右弹性空间确保居中
  contentLayout->addItem(
      new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum));

  // 左侧容器（占10%）
  QWidget *leftContainer = new QWidget(contentContainer);
    //leftContainer->setStyleSheet("border: 1px solid yellow;");

  leftLayout = new QVBoxLayout(leftContainer);
  leftLayout->setSpacing(10);                  // 左侧垂直布局间距
  leftLayout->setContentsMargins(0, 0, 0, 10); // 左侧垂直布局边距

  for (int i = 0; i < 4; i++) {
    // 第一个格子：天气和传感器信息（占15%）
    if (i == 0) {
      // 初始化Weather对象
      this->weather = new Weather(leftContainer);

      // 获取第一个闸机设备信息
      DeviceInfo info;
      if (!devices.isEmpty()) {
        QString firstDeviceID = devices.keys().first();
        qDebug() << "第一个设备ID: " << firstDeviceID;
        info = getDeviceInfoByID(firstDeviceID);
      } else {
        info = getDeviceInfoByID(""); // 使用空ID获取默认信息
      }
      // 暂存设备信息，待UI初始化完成后设置
      this->initialDeviceInfo = info;
      weather->setWeatherInfo(info.temperature, info.humidity, info.windSpeed, info.windDirection, info.visibility, info.rainfall, info.gateStatus, info.lightStatus);
      //weather->setWeatherIcon(":/resources/weather/clear_day.png");
      this->leftLayout->addWidget(weather,15); // 设置拉伸因子为15，将天气部件添加到左侧区域
    }

    // 第二个格子：封闭放行饼图容器（占35%）
    if (i == 1) {
      // 创建饼图容器
      QGroupBox *chartContainer = new QGroupBox("封闭/放行统计", leftContainer);
      chartContainer->setStyleSheet(
          "QGroupBox { border: 1px solid #2c3c76; border-radius: 3px; margin-top: 10px; color: white; font-size: 14px; font-weight: bold; background: transparent; }"
          "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 3px 0 3px; }"
      );
      QVBoxLayout *chartLayout = new QVBoxLayout(chartContainer);
      chartLayout->setSpacing(5);
      chartLayout->setContentsMargins(0, 0, 0, 0);

      // 初始化饼图组件
      m_pieChart = new QChart();
      m_pieChart->setBackgroundVisible(false);
      m_pieChartView = new QChartView(m_pieChart, chartContainer);
      m_pieChartView->setRenderHint(QPainter::Antialiasing);
      m_pieChartView->setStyleSheet("background: transparent; border: none;");
      chartLayout->addWidget(m_pieChartView);

      // 初始统计数据
      int close = 0, open = 0;
      for (auto it = devices.begin(); it != devices.end(); ++it) {
          if (it.value()->isClosed()) close++;
          else open++;
      }
      updatePieChart(close, open); // 调用更新方法

      leftLayout->addWidget(chartContainer, 35);
    }

    // 第三个格子：车流量统计（10%）
    if (i == 2) {
      QGroupBox *chartContainer = new QGroupBox("车流量统计", leftContainer);
      chartContainer->setStyleSheet(
          "QGroupBox { border: 1px solid #2c3c76; border-radius: 3px; margin-top: 10px; color: white; font-size: 14px; font-weight: bold; background: transparent; }"
          "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 3px 0 3px; }"
      );
      QVBoxLayout *chartLayout = new QVBoxLayout(chartContainer);
      chartLayout->setSpacing(5);
      chartLayout->setContentsMargins(10, 15, 10, 10);
      DeviceInfo info;
      if (!devices.isEmpty()) {
        QString firstDeviceID = devices.keys().first();
        info = getDeviceInfoByID(firstDeviceID);
      } else { info = getDeviceInfoByID(""); }
      m_enterCar = new QLabel("最近一小时进入车辆数：" + info.enterCar, chartContainer);
      m_enterCar->setStyleSheet("color: white; font-size: 12px;");
      chartLayout->addWidget(m_enterCar);
      leftLayout->addWidget(chartContainer, 10); // 占25%
    }

    // 第四个格子：管控记录（40%）
    if (i == 3) {
      QGroupBox *chartContainer = new QGroupBox("管控记录", leftContainer);
      chartContainer->setStyleSheet(
          "QGroupBox { border: 1px solid #2c3c76; border-radius: 3px; margin-top: 10px; color: white; font-size: 14px; font-weight: bold; background: transparent; }"
          "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 3px 0 3px; }"
      );
      QVBoxLayout *chartLayout = new QVBoxLayout(chartContainer);
      chartLayout->setSpacing(5);
      chartLayout->setContentsMargins(0, 5, 0, 0);
      // 添加管控记录多行文本
      controlLogTextEdit = new QTextEdit(chartContainer);
      controlLogTextEdit->setReadOnly(true);
      // 设置滚动条颜色为#18234f
      //controlLogTextEdit->verticalScrollBar()->setStyleSheet("QScrollBar:vertical { background-color: rgb(15, 169, 207); } QScrollBar::handle:vertical { background-color: #18234f; border-radius: 4px; }");
      controlLogTextEdit->setStyleSheet("background-color: #18234F; color: white; border: 1px solid #0f214f; padding: 5px;");
      controlLogTextEdit->setMinimumHeight(100);
      chartLayout->addWidget(controlLogTextEdit);
      QStringList logLines = ControlLog::readLog(50);
      controlLogTextEdit->setText(logLines.join("\n"));
      leftLayout->addWidget(chartContainer, 40); // 占40%
    }
  }

  contentLayout->addWidget(leftContainer, 15);

  // 中间容器（占70%）
  QWidget *centerContainer = new QWidget(contentContainer);
  // centerContainer->setStyleSheet("border: 1px solid yellow;"); //solid
  // #2c3c76;
  QVBoxLayout *centerLayout = new QVBoxLayout(centerContainer);
  centerLayout->setContentsMargins(0, 0, 0, 10);

  // 上半部分容器（占50%高度）
  QWidget *topContainer = new QWidget(centerContainer);
  topContainer->setStyleSheet("border: 1px solid #2c3c76;");
  QHBoxLayout *topLayout = new QHBoxLayout(topContainer);
  topLayout->setContentsMargins(0, 0, 0, 0);

  // 左侧容器
  QWidget *leftContainer1 = new QWidget(topContainer);
  leftContainer1->setStyleSheet("border: 1px solid #2c3c76; background-color: #ffffff;");
  QVBoxLayout *leftLayout = new QVBoxLayout(leftContainer1);
  leftLayout->setContentsMargins(0, 0, 0, 0);
  Map *mapWidget = new Map(leftContainer1);
  mapWidget->scale(0.5, 0.5); // 设置缩放
  mapWidget->centerOn(mapWidget->mapToScene(mapWidget->viewport()->rect().center()) + QPointF(-500,180));
  leftLayout->addWidget(mapWidget);
  topLayout->addWidget(leftContainer1, 1);

  // 右侧主视频容器
  rightContainer1 = new QWidget(topContainer);
  rightContainer1->setStyleSheet("border: 1px solid #2c3c76;");
  QVBoxLayout *rightLayout1 = new QVBoxLayout(rightContainer1);
  rightLayout1->setContentsMargins(5, 5, 5, 5);
  rightLayout1->setSpacing(2);
  rightLayout1->addStretch();

  QLabel *mainVideoLabel = new QLabel("主视频加载中...", rightContainer1);
  mainVideoLabel->setAlignment(Qt::AlignCenter);
  mainVideoLabel->setStyleSheet("color: white; font-size:16px; border: 1px solid #0f214f;");
  rightLayout1->addWidget(mainVideoLabel);

  QLabel *mainVideoErrorLabel = new QLabel("等待连接...", rightContainer1);
  mainVideoErrorLabel->setAlignment(Qt::AlignCenter);
  mainVideoErrorLabel->setStyleSheet("color: white; font-size: 14px; border: 1px solid #0f214f;");
  rightLayout1->addWidget(mainVideoErrorLabel);

  rightLayout1->addStretch();
  topLayout->addWidget(rightContainer1, 1);

  centerLayout->addWidget(topContainer, 1); // 上半部分占50%

  // 下半部分容器（占50%高度）
  QWidget *bottomContainer = new QWidget(centerContainer);
  bottomContainer->setStyleSheet("border: 1px solid #2c3c76;");
  QVBoxLayout *bottomLayout = new QVBoxLayout(bottomContainer);
  bottomLayout->setContentsMargins(0, 0, 0, 0);

  // 创建网格布局容器
  QWidget *gridContainer = new QWidget(bottomContainer);
  QGridLayout *gridLayout = new QGridLayout(gridContainer);
  gridLayout->setContentsMargins(0, 0, 0, 0);
  gridLayout->setSpacing(0);

  // 创建8个视频副窗容器
  // 使用数组存储视频容器指针，方便循环初始化
  QWidget** videoCons[8] = {&videoCon1, &videoCon2, &videoCon3, &videoCon4, &videoCon5, &videoCon6, &videoCon7, &videoCon8};
  
  for (int i = 0; i < 8; i++) {
      // 创建视频容器
      *videoCons[i] = new QWidget(gridContainer);
      (*videoCons[i])->setObjectName(QString("videoCon%1").arg(i + 1));
      (*videoCons[i])->setStyleSheet("border: 1px solid #2c3c76;");
      
      // 添加视频加载失败提示文字
      QVBoxLayout *layout = new QVBoxLayout(*videoCons[i]);
      layout->setSpacing(2); // 减小控件间距
      layout->addStretch(); // 上部弹性空间
      
      QLabel *label = new QLabel("等待视频信号连接", *videoCons[i]);
      label->setAlignment(Qt::AlignCenter);
      label->setStyleSheet("color: white; font-size:16px; border: 1px solid #0f214f;");
      layout->addWidget(label);
      
      // 添加错误信息行
      QLabel *errorLabel = new QLabel("海康摄像机连接中...", *videoCons[i]);
      errorLabel->setAlignment(Qt::AlignCenter);
      errorLabel->setStyleSheet("color: white; font-size: 14px; border: 1px solid #0f214f;");
      layout->addWidget(errorLabel);
      
      layout->addStretch(); // 下部弹性空间
      int row = i / 4;
      int col = i % 4;
      gridLayout->addWidget(*videoCons[i], row, col);
  }

  bottomLayout->addWidget(gridContainer);
  // 下半部分可以留空或添加其他内容
  centerLayout->addWidget(bottomContainer, 1); // 下半部分占50%
  contentLayout->addWidget(centerContainer, 70); // 中间容器占70%

  // 右侧容器（占10%）
  QWidget *rightContainer = new QWidget(contentContainer);
  QVBoxLayout *rightLayout = new QVBoxLayout(rightContainer);
  rightLayout->setSpacing(10);
  rightLayout->setContentsMargins(0, 0, 0, 10);

  // 第一行占70%
  QGroupBox *rightCell1 = new QGroupBox("设备列表", rightContainer);
  rightCell1->setStyleSheet(
        "QGroupBox { border: 1px solid #2c3c76; border-radius: 3px; margin-top: 10px; color: white; font-size: 14px; font-weight: bold; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 3px 0 3px; }");
  //rightCell1->setContentsMargins(5, 20, 5, 5);
  rightLayout->addWidget(rightCell1, 7);
  QVBoxLayout *deviceListLayout = new QVBoxLayout(rightCell1); // 添加垂直布局
  deviceListLayout->setContentsMargins(5, 12, 5, 5);
  QScrollArea *scrollArea = new QScrollArea(rightCell1); // 添加滚动区域
  scrollArea->setWidgetResizable(true); // 设置滚动区域可调整大小是否可调
  scrollArea->setStyleSheet(
      "border: 1px solidrgb(123, 224, 7)"); // 设置滚动区域边框

  // 创建列表容器
  QWidget *listWidget = new QWidget();
  listLayout = new QVBoxLayout(listWidget);
  listLayout->setSpacing(5);
  listLayout->setContentsMargins(0, 0, 0, 0);

  // 获取设备信息（使用第一个设备的信息）
  DeviceInfo info;
  if (!devices.isEmpty()) {
    QString firstDeviceID = devices.keys().first();
    info = getDeviceInfoByID(firstDeviceID);
  } else {
    info = getDeviceInfoByID("");
  }

  // 设备信息内容
  QString deviceStyle =
      "color: white; font-size: 12px; border: 1px solid #0f214f;";

  // 创建标签时指定父对象，确保内存正确管理
  m_deviceCode = new QLabel("设备编码：" + info.deviceCode, rightCell1);
  m_deviceName = new QLabel("设备名称：" + info.deviceName, rightCell1); 
  m_videoAddress = new QLabel("视频地址：" + info.videoAddress, rightCell1);
  m_deviceRemark = new QLabel("设备备注：" + info.remark, rightCell1);
  m_creationTime = new QLabel("创建时间：" + info.creationTime, rightCell1);

  QVector<QLabel *> deviceLabels = {
    m_deviceCode, m_deviceName, m_videoAddress, m_deviceRemark, m_creationTime};

  for (QLabel *label : deviceLabels) {
    label->setStyleSheet(deviceStyle);
    label->setMinimumHeight(20);
    deviceListLayout->addWidget(label);
  }
  // 初始化设备信息显示
  setDeviceInfo(initialDeviceInfo.deviceName, initialDeviceInfo.deviceCode,
                initialDeviceInfo.videoAddress,
                initialDeviceInfo.remark,
                initialDeviceInfo.creationTime);
  // 分割线 我是一条分割线
  QFrame *divider = new QFrame();
  divider->setFrameShape(QFrame::HLine);
  divider->setStyleSheet("background-color: #2c3c76; margin:5px 0;");

  deviceListLayout->addWidget(divider);
  deviceListLayout->addWidget(scrollArea); // 将滚动区域添加到垂直布局
  scrollArea->setWidget(listWidget); // 将设备列表添加到滚动区域

  // 调用刷新设备列表函数
  refreshDeviceList();

  // 第二行占30% - 设备控制区域
  QGroupBox *deviceControlContainer = new QGroupBox("设备控制", rightContainer);
  deviceControlContainer->setStyleSheet("border: 1px solid #2c3c76; color: white; font-weight: bold; font-size: 12px;");
  QVBoxLayout *deviceControlLayout = new QVBoxLayout(deviceControlContainer);
  deviceControlLayout->setSpacing(10);
  deviceControlLayout->setContentsMargins(10, 20, 10, 10);

  // 创建按钮网格布局
  QGridLayout *buttonGridLayout = new QGridLayout();
  buttonGridLayout->setSpacing(10); // 按钮间距

  // 创建左侧按钮（蓝色）
  QPushButton *selectAllButton =
      new QPushButton("全选", deviceControlContainer);
  QPushButton *invertSelectionButton =
      new QPushButton("反选", deviceControlContainer);
  QPushButton *deselectAllButton =
      new QPushButton("全不选", deviceControlContainer);

  // 设置左侧按钮样式（蓝色）
  QString blueButtonStyle = "QPushButton {"
                            "    background-color: #4ea1fe;"
                            "    color: white;"
                            "    border: none;"
                            "    padding: 8px 15px;" 
                            "    font-size: 11px;" // 按钮字体大小
                            "    border-radius: 5px;"
                            "}"
                            "QPushButton:hover {"
                            "    background-color: #3a8ae0;"
                            "}"
                            "QPushButton:pressed {"
                            "    background-color: #2a7acd;"
                            "}";

  selectAllButton->setStyleSheet(blueButtonStyle);
  invertSelectionButton->setStyleSheet(blueButtonStyle);
  deselectAllButton->setStyleSheet(blueButtonStyle);

  // 创建中间按钮（绿色）
  QPushButton *openRampButton =
      new QPushButton("开放匝道", deviceControlContainer);
  QPushButton *closeRampButton =
      new QPushButton("封闭匝道", deviceControlContainer);
  QPushButton *openAllButton =
      new QPushButton("打开视频", deviceControlContainer);
  // 中间按钮
  QPushButton *openLightBtn =
      new QPushButton("打开灯光", deviceControlContainer);
  QPushButton *closeLightBtn =
      new QPushButton("关闭灯光", deviceControlContainer);
  QPushButton *startCallBtn =
      new QPushButton("进行通话", deviceControlContainer);

  // 设置右侧按钮样式（绿色）
  QString greenButtonStyle = "QPushButton {"
                             "    background-color: #71bd1d;"
                             "    color: white;"
                             "    border: none;"
                             "    padding: 8px 15px;"
                             "    font-size: 11px;"
                             "    border-radius: 5px;"
                             "}"
                             "QPushButton:hover {"
                             "    background-color: #5fa81a;"
                             "}"
                             "QPushButton:pressed {"
                             "    background-color: #4d9517;"
                             "}";

  openRampButton->setStyleSheet(greenButtonStyle);  // 开放匝道
  closeRampButton->setStyleSheet(greenButtonStyle); // 封闭匝道
  openAllButton->setStyleSheet(greenButtonStyle);   // 打开视频

  openLightBtn->setStyleSheet(greenButtonStyle);  // 打开灯光
  closeLightBtn->setStyleSheet(greenButtonStyle); // 关闭灯光
  startCallBtn->setStyleSheet(greenButtonStyle);  // 进行通话

  // 添加按钮到网格布局
  buttonGridLayout->addWidget(selectAllButton, 0, 0);
  buttonGridLayout->addWidget(invertSelectionButton, 1, 0);
  buttonGridLayout->addWidget(deselectAllButton, 2, 0);
 
  // 第二列（中间）
  buttonGridLayout->addWidget(openRampButton, 0, 1);
  buttonGridLayout->addWidget(closeRampButton, 1, 1);
  buttonGridLayout->addWidget(openAllButton, 2, 1);

  // 第三列（右侧）
  buttonGridLayout->addWidget(openLightBtn, 0, 2);
  buttonGridLayout->addWidget(closeLightBtn, 1, 2);
  buttonGridLayout->addWidget(startCallBtn, 2, 2);

  // 添加按钮到网格布局
  deviceControlLayout->addLayout(buttonGridLayout);
  
  // 添加分割线
  QFrame *divider2 = new QFrame(deviceControlContainer);
  divider2->setFrameShape(QFrame::HLine);
  divider2->setFrameShadow(QFrame::Sunken);
  divider2->setStyleSheet("background-color: #2c3c76;");
  deviceControlLayout->addWidget(divider2);
  
  // 添加水平布局包含刷新视频按钮和输入框
  QHBoxLayout *refreshVideoLayout = new QHBoxLayout();
  refreshVideoLayout->setSpacing(10);
  refreshVideoLayout->setContentsMargins(0, 5, 0, 5);
  
  // 创建刷新视频按钮（作为成员变量）
  refreshVideoBtn = new QPushButton("刷新视频", deviceControlContainer);
  refreshVideoBtn->setStyleSheet("QPushButton {\n" 
                               "    background-color: #2c3c76;\n" 
                               "    color: white;\n" 
                               "    border: none;\n" 
                               "    padding: 5px 10px;\n" 
                               "    font-size: 12px;\n" 
                               "}\n" 
                               "QPushButton:hover {\n" 
                               "    background-color: #3c4c86;\n" 
                               "}");
  refreshVideoLayout->addWidget(refreshVideoBtn);
  
  // 创建输入框（作为成员变量）
  videoInputEdit = new QLineEdit(deviceControlContainer);
  videoInputEdit->setStyleSheet("QLineEdit {\n" 
                              "    background-color: #1e1e2f;\n" 
                              "    color: white;\n" 
                              "    border: 1px solid #2c3c76;\n" 
                              "    padding: 5px;\n" 
                              "    font-size: 12px;\n" 
                              "}");
  refreshVideoLayout->addWidget(videoInputEdit);
  
  deviceControlLayout->addLayout(refreshVideoLayout);
  
  deviceControlLayout->addStretch(); // 添加垂直弹性空间
  rightLayout->addWidget(deviceControlContainer, 2);

  // 第三行占10% - 容纳两个按钮
  QWidget *buttonRow = new QWidget(rightContainer);
  QHBoxLayout *buttonRowLayout = new QHBoxLayout(buttonRow);
  buttonRowLayout->setSpacing(5);
  buttonRow->setContentsMargins(0, 0, 0, 0);
  buttonRowLayout->setContentsMargins(10, 5, 10, 5);

  buttonRow->setStyleSheet("border: 1px solid #2c3c76;");
  buttonRowLayout->addStretch(); 

  // 创建管理页面按钮
  managerButton = new QPushButton("管理页面", buttonRow);
  QString managerButtonStyle = "QPushButton {"
                               "    background-color: #2ecc71;"
                               "    color: white;"
                               "    border: none;"
                               "    padding: 8px 10px;" // 管理页面按钮大小
                               "    font-size: 16px;"
                               "    border-radius: 8px;"
                               "}"
                               "QPushButton:hover {"
                               "    background-color: #27ae60;"
                               "}"
                               "QPushButton:pressed {"
                               "    background-color: #219653;"
                               "}";
  managerButton->setStyleSheet(managerButtonStyle);

  // 创建退出系统按钮
  exitButton = new QPushButton("退出系统", buttonRow);
  QString exitButtonStyle = "QPushButton {"
                            "    background-color: #e74c3c;"
                            "    color: white;"
                            "    border: none;"
                            "    padding: 8px 10px;"
                            "    font-size: 16px;"
                            "    border-radius: 8px;"
                            "}"
                            "QPushButton:hover {"
                            "    background-color: #c0392b;"
                            "}"
                            "QPushButton:pressed {"
                            "    background-color: #922b21;"
                            "}";
  exitButton->setStyleSheet(exitButtonStyle);

  buttonRowLayout->addWidget(managerButton);
  buttonRowLayout->addWidget(exitButton);
  buttonRowLayout->addStretch(); 
  rightLayout->addWidget(buttonRow, 1);

  contentLayout->addWidget(rightContainer, 15);
  contentLayout->addItem(
      new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum));

  mainLayout->addWidget(contentContainer, 1);

  // 为所有按钮设置动画
  QList<QPushButton *> allButtons = {
      managerButton,     exitButton,     selectAllButton, invertSelectionButton,
      deselectAllButton, openRampButton, closeRampButton, openAllButton,
      openLightBtn,      closeLightBtn,  startCallBtn, refreshVideoBtn,
  };

  for (QPushButton *button : allButtons) {
    setupButtonAnimation(button);
  }

  // 连接信号和槽
  connect(managerButton, &QPushButton::clicked, this,
          &Index::onManagerButtonClicked);
  connect(exitButton, &QPushButton::clicked, this, &Index::onExitButtonClicked);
  connect(selectAllButton, &QPushButton::clicked, this,
          &Index::onSelectAllClicked);
  connect(invertSelectionButton, &QPushButton::clicked, this,
          &Index::onInvertSelectionClicked);
  connect(deselectAllButton, &QPushButton::clicked, this,
          &Index::onDeselectAllClicked);
  connect(openRampButton, &QPushButton::clicked, this,
          &Index::onOpenRampClicked);
  connect(closeRampButton, &QPushButton::clicked, this,
          &Index::onCloseRampClicked);
  connect(openAllButton, &QPushButton::clicked, this, &Index::onOpenAllClicked);
  // 连接新增按钮信号槽
  connect(openLightBtn, &QPushButton::clicked, this,
          &Index::onOpenLightClicked);
  connect(closeLightBtn, &QPushButton::clicked, this,
          &Index::onCloseLightClicked);
  connect(startCallBtn, &QPushButton::clicked, this,
          &Index::onStartCallClicked);
  
  // 连接刷新视频按钮信号槽
  connect(refreshVideoBtn, &QPushButton::clicked, this, &Index::onRefreshVideoClicked);
}

// 全选按钮实现
void Index::onSelectAllClicked() {
  qDebug() << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
           << "全选按钮被点击";
  for (QCheckBox *checkBox : deviceCheckboxes) {
    checkBox->setChecked(true);
  }
}

// 反选按钮实现
void Index::onInvertSelectionClicked() {
  qDebug() << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
           << "反选按钮被点击";
  for (QCheckBox *checkBox : deviceCheckboxes) {
    checkBox->setChecked(!checkBox->isChecked());
  }
}

// 全不选按钮实现
void Index::onDeselectAllClicked() {
  qDebug() << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
           << "全不选按钮被点击";
  for (QCheckBox *checkBox : deviceCheckboxes) {
    checkBox->setChecked(false);
  }
}

// 开放匝道按钮实现
void Index::onOpenRampClicked() {
  // 创建networker对象（使用成员变量确保生命周期）
  if (!m_networker) {
    m_networker = new networker(this);
    // 连接关闭悬浮窗信号
    connect(m_networker, &networker::closeFloatingWindow, m_floatingWindows, &FloatingWindows::closeFloatingWindow);
    // 连接信号槽接收异步结果（只连接一次）
    connect(m_networker, &networker::commandSent, this, [=](bool success, const QString &error, const QString &deviceCode, const QString &deviceName) {
        if (success) {
            qDebug() << "命令发送成功"; 
            ControlLog::writeLog("[admin]", "命令发送给设备: " + deviceCode + " " + deviceName + " 成功", 1);
        } else {
            qDebug() << "命令发送失败:" << error;
            ControlLog::writeLog("[admin]", "命令发送给设备: " + deviceCode + " " + deviceName + " 失败", 2);
        }
    });
  }
  m_floatingWindows->createFloatingWindow();
  for (turnstile *device : selectedDevices.values()) {
    // device->openRamp(); // 假设turnstile类有此方法
    qDebug() << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
             << "开放匝道: " << device->deviceCode() << device->deviceName();
    ControlLog::writeLog("[admin]", "开放匝道: " + device->deviceCode() + " " + device->deviceName(), 1);
    QString ip = device->deviceIP();
    int port = device->devicePort();   
    // 调用FloatingWindows类的addProgressBar方法添加进度条
    if (m_floatingWindows) { 
        m_floatingWindows->addProgressBar(15, device->deviceName());}
    // 发送命令，传递设备信息作为额外参数
    m_networker->sendCommand(ip, port, QByteArray("A"), device->deviceCode(), device->deviceName());
  }
}

// 关闭匝道按钮实现
void Index::onCloseRampClicked() {
  // 使用已有的networker对象
  if (!m_networker) {
    m_networker = new networker(this);
    // 连接关闭悬浮窗信号
    connect(m_networker, &networker::closeFloatingWindow, m_floatingWindows, &FloatingWindows::closeFloatingWindow);
    // 连接信号槽接收异步结果（只连接一次）
    connect(m_networker, &networker::commandSent, this, [=](bool success, const QString &error, const QString &deviceCode, const QString &deviceName) {
        if (success) {
            qDebug() << "命令发送成功"; 
            ControlLog::writeLog("[admin]", "命令发送给设备: " + deviceCode + " " + deviceName + " 成功", 1);
        } else {
            qDebug() << "命令发送失败:" << error;
            ControlLog::writeLog("[admin]", "命令发送给设备: " + deviceCode + " " + deviceName + " 失败", 2);
        }
    });
  }

  m_floatingWindows->createFloatingWindow();
  for (turnstile *device : selectedDevices.values()) {
    // device->closeRamp(); // 假设turnstile类有此方法
    qDebug() << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
             << "关闭匝道: " << device->deviceCode() << device->deviceName();
    ControlLog::writeLog("[admin]", "关闭匝道: " + device->deviceCode() + " " + device->deviceName(), 1);
    QString ip = device->deviceIP();
    int port = device->devicePort();
    // 调用FloatingWindows类的addProgressBar方法添加进度条
    if (m_floatingWindows) {
      m_floatingWindows->addProgressBar(15, device->deviceName());}
    // 发送命令，传递设备信息作为额外参数
    m_networker->sendCommand(ip, port, QByteArray("B"), device->deviceCode(), device->deviceName());
    // 原if (success)逻辑已整合至信号槽处理中
  }
}

// 打开视频
void Index::onOpenAllClicked() {
  // 只关闭当前设备关联的视频窗口
  CameraManager::GetInstance()->closeCameraPreview((HWND)rightContainer1->winId());
  
  // 清理rightContainer1容器中所有内容
  QList<QWidget*> children = rightContainer1->findChildren<QWidget*>();
  foreach(QWidget *child, children) { delete child; }
  
  // 使用最近一次选中的设备ID获取设备信息
  if (!lastSelectedDeviceID.isEmpty() && devices.contains(lastSelectedDeviceID)) {
    turnstile *device = devices.value(lastSelectedDeviceID);
    QString ip = device->videoIP();
    
    // 使用CameraManager打开视频预览
    bool ret = CameraManager::GetInstance()->openCameraPreview(ip, 8000, "admin", "BJjywz12.3", (HWND)rightContainer1->winId(), 0);
    
    if (ret) {
      ControlLog::writeLog("system", "视频主预览监控成功: " + device->deviceCode() + " " + device->deviceName(), 1);
    } else {
      ControlLog::writeLog("system", "视频主预览监控失败: " + device->deviceCode() + " " + device->deviceName(), 2);
    }
  }
}

void Index::onOpenLightClicked() { 
  qDebug() << "打开灯光按钮被点击";
  ControlLog::writeLog("[admin]", "打开灯光按钮被点击", 1);
  networker net;
  
  for (turnstile *device : selectedDevices.values()) {
    // device->closeRamp(); // 假设turnstile类有此方法
    qDebug() << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
             << "打开灯光: " << device->deviceCode() << device->deviceName();
    ControlLog::writeLog("[admin]", "打开灯光命令发送给设备: " + device->deviceCode() + " " + device->deviceName() + " 成功", 1);
    QString ip = device->deviceIP();
    int port = device->devicePort();
    
    // 创建database实例
    database db;
    if(db.initDatabase()) {
        // 只更新light_status字段，其他字段保持不变
        // 注意：openLight表示打开灯光，应该设置为"1"
        db.updateSensorInfo(device->deviceCode(), 
                          "__NO_CHANGE__", // weather不更新
                          -999.0,          // temperature不更新
                          -1.0,            // humidity不更新
                          -1.0,            // wind_speed不更新
                          "__NO_CHANGE__", // wind_direction不更新
                          -1,              // visibility不更新
                          -1.0,            // rainfall不更新
                          "__NO_CHANGE__", // gate_status不更新
                          "1",             // 只更新light_status为"1"（打开灯光）
                          "__NO_CHANGE__", // speaker_status不更新
                          -1,              // enter_car不更新
                          "__NO_CHANGE__"  // log_time不更新
                         );
    } else {
        qDebug() << "数据库初始化失败，无法更新设备状态";
    }
    
    // 连接信号槽接收异步结果
    connect(&net, &networker::commandSent, this, [=](bool success, const QString &error) {
        if (success) {
            qDebug() << "命令发送成功";
            ControlLog::writeLog("[admin]", "打开灯光命令发送给设备: " + device->deviceCode() + " " + device->deviceName() + " 成功", 1);
        } else {
            qDebug() << "命令发送失败:" << error;
            ControlLog::writeLog("[admin]", "打开灯光命令发送给设备: " + device->deviceCode() + " " + device->deviceName() + " 失败", 1);
        }
    });
    // 发送命令（无返回值）
    net.sendCommand(ip, port, QByteArray("C"));
    // 原if (success)逻辑已整合至信号槽处理中
  }
  refreshDeviceList();
}
void Index::onCloseLightClicked() { 
  qDebug() << "关闭灯光按钮被点击";
  ControlLog::writeLog("[admin]", "关闭灯光按钮被点击", 1);
  networker net;
  for (turnstile *device : selectedDevices.values()) {
    // device->closeRamp(); // 假设turnstile类有此方法
    qDebug() << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
             << "关闭灯光: " << device->deviceCode() << device->deviceName();
    QString ip = device->deviceIP();
    int port = device->devicePort();

    // 创建database实例
    database db;
    if(db.initDatabase()) {
        // 只更新light_status字段，其他字段保持不变
        // 注意：closeLight表示关闭灯光，应该设置为"0"
        db.updateSensorInfo(device->deviceCode(), 
                          "__NO_CHANGE__", // weather不更新
                          -999.0,          // temperature不更新
                          -1.0,            // humidity不更新
                          -1.0,            // wind_speed不更新
                          "__NO_CHANGE__", // wind_direction不更新
                          -1,              // visibility不更新
                          -1.0,            // rainfall不更新
                          "__NO_CHANGE__", // gate_status不更新
                          "0",             // 只更新light_status为"0"（关闭灯光）
                          "__NO_CHANGE__", // speaker_status不更新
                          -1,              // enter_car不更新
                          "__NO_CHANGE__"  // log_time不更新
                         );
    } else {
        qDebug() << "数据库初始化失败，无法更新设备状态";
    }
    
    // 连接信号槽接收异步结果
    connect(&net, &networker::commandSent, this, [=](bool success, const QString &error) {
        if (success) {
            qDebug() << "命令发送成功";
            ControlLog::writeLog("[admin]", "关闭灯光命令发送给设备: " + device->deviceCode() + " " + device->deviceName() + " 成功", 1);
        } else {
            qDebug() << "命令发送失败:" << error;
            ControlLog::writeLog("[admin]", "关闭灯光命令发送给设备: " + device->deviceCode() + " " + device->deviceName() + " 失败", 1);
        }
    });
    // 发送命令（无返回值）
    net.sendCommand(ip, port, QByteArray("D"));
    // 原if (success)逻辑已整合至信号槽处理中
  }
  refreshDeviceList();
}

void Index::onStartCallClicked() {
  qDebug() << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
           << "呼叫按钮被点击";
  ControlLog::writeLog("[admin]", "呼叫按钮被点击", 0);
  // for (turnstile *device : selectedDevices.values()) {
  //   // device->closeRamp(); // 假设turnstile类有此方法
  //   qDebug() << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
  //            << "关闭灯光: " << device->deviceCode() << device->deviceName();
  //   QString ip = device->deviceIP();
  //   int port = device->devicePort();

  //   // 创建database实例
  //   database db;
  //   if(db.initDatabase()) {
  //       // 只更新light_status字段，其他字段保持不变
  //       // 注意：closeLight表示关闭灯光，应该设置为"0"
  //       db.updateSensorInfo(device->deviceCode(), 
  //                         "__NO_CHANGE__", // weather不更新
  //                         -999.0,          // temperature不更新
  //                         -1.0,            // humidity不更新
  //                         -1.0,            // wind_speed不更新
  //                         "__NO_CHANGE__", // wind_direction不更新
  //                         -1,              // visibility不更新
  //                         -1.0,            // rainfall不更新
  //                         "__NO_CHANGE__", // gate_status不更新
  //                         "__NO_CHANGE__",             // light_status不更新
  //                         "1", // speaker_status 模式1
  //                         -1,              // enter_car不更新
  //                         "__NO_CHANGE__"  // log_time不更新
  //                        );
  //   } else {
  //       qDebug() << "数据库初始化失败，无法更新设备状态";
  //   }
  // }
  // refreshDeviceList();
  HASCamera::GetInstance()->stopPlay();       
}

// 刷新设备列表
void Index::refreshDeviceList() {
  // 检查listLayout是否有效
  if (!listLayout) {
    qDebug() << "错误：refreshDeviceList（）中的listLayout为零";
    return;
  }
  
  // 清空现有的设备复选框列表
  deviceCheckboxes.clear();
  selectedDevices.clear();
  
  // 加载数据库数据，重新实例化对象
  turnstile::deleteAllInstances();
  devices = turnstile::loadFromDatabase();

  // 清空布局中的所有控件
  QLayoutItem *item;
  while ((item = listLayout->takeAt(0)) != nullptr) {
    if (item->widget()) {
      delete item->widget();
    }
    delete item;
  }
  
  // 准备设备列表并按设备编号排序
  QList<QPair<QString, turnstile*>> deviceList;
  for (auto it = devices.begin(); it != devices.end(); ++it) {
      deviceList.append(qMakePair(it.key(), it.value()));
  }
  
  // 按设备编号从小到大排序
  std::sort(deviceList.begin(), deviceList.end(), [](const QPair<QString, turnstile*>& a, const QPair<QString, turnstile*>& b) {
      return a.second->deviceCode().toInt() < b.second->deviceCode().toInt();
  });
  
  // 遍历设备列表，创建复选框
  for (const auto& pair : deviceList) {
      turnstile* ts = pair.second;
      
      // 根据灯和喇叭状态添加相应符号
      QString statusSymbols;
      // 灯状态判断：isLightClosed()返回true表示灯关闭，false表示灯开启
      if (!ts->isLightClosed()) { statusSymbols += "💡"; } 
      else { statusSymbols += "⚫️"; }
      // 喇叭状态判断：speakerStatus()返回值大于等于1表示喇叭开启，0表示关闭
      if (ts->speakerStatus().toInt() == 1) { statusSymbols += "🔈"; } 
      else if (ts->speakerStatus().toInt() >= 2) {statusSymbols += "🔃";}
      else { statusSymbols += "🔇"; }
      
      // 创建带状态符号的复选框文本
      QString checkboxText = QString("%1%2/%3").arg(statusSymbols).arg(ts->deviceCode()).arg(ts->deviceName());
      QCheckBox *checkBox = new QCheckBox(checkboxText);
      
      // 设置复选框样式，根据闸机状态设置不同颜色
      QString textColor = ts->isClosed() ? "#e74c3c" : "#79c996";
      checkBox->setStyleSheet(QString("QCheckBox { color: %1; padding: 3px; } "
      "QCheckBox::indicator { width: 12px; height: 12px; border: 1px solid #5b6996; border-radius: 2px; } "
      "QCheckBox::indicator:checked { background-color: #c8cce7; border: 1px solid #fffdd7; }").arg(textColor));

      // 存储设备ID和指针信息
      checkBox->setProperty("deviceId", pair.first);
      checkBox->setProperty("devicePtr", QVariant::fromValue(ts));
      
      // 添加到布局和列表
      listLayout->addWidget(checkBox);
      deviceCheckboxes.append(checkBox);
      
      // 连接复选框状态变化信号，使用UniqueConnection标志确保只连接一次
      connect(checkBox, &QCheckBox::checkStateChanged, this, &Index::onDeviceCheckboxChanged, Qt::UniqueConnection);
  }
  
  // 添加弹性空间到列表底部
  listLayout->addStretch();
}

// 设备复选框状态变化槽函数
void Index::onDeviceCheckboxChanged(int state) {
  QCheckBox *checkBox = qobject_cast<QCheckBox *>(sender());
  if (!checkBox)
    return;

  QString deviceId = checkBox->property("deviceId").toString();
  turnstile *device = checkBox->property("devicePtr").value<turnstile *>();

  if (state == Qt::Checked) {
    selectedDevices[deviceId] = device;
    // 更新最近选中的设备ID并刷新天气组件信息
    lastSelectedDeviceID = deviceId;
    qDebug() << "选中设备: " << deviceId;
    ControlLog::writeLog("[admin]", "选中设备: " + deviceId, 0);
    DeviceInfo info = getDeviceInfoByID(lastSelectedDeviceID); // 根据设备ID获取设备信息
    setDeviceInfo(info.deviceName, info.deviceCode, info.videoAddress, info.remark, info.creationTime); // 更新设备基本信息
    setEnterCar(info.enterCar); // 更新进入车辆数
    weather->setWeatherInfo(info.temperature, info.humidity, info.windSpeed, info.windDirection, info.visibility, info.rainfall, info.gateStatus, info.lightStatus);
  } else {
    selectedDevices.remove(deviceId); // 从选中设备列表中移除设备
  }
}

// 更新设备信息
void Index::setDeviceInfo(const QString &name, const QString &code,
                          const QString &video, const QString &remark, const QString &time) {
  if (m_deviceName.isNull() || m_videoAddress.isNull() || m_deviceRemark.isNull() || m_deviceCode.isNull()) {
    qCritical() << "设备信息标签未正确初始化！";
    return;
  }
  m_deviceName->setText("设备名称：" + name);
  m_deviceCode->setText("设备编码：" + code);
  QString formattedVideoAddress =
      QString("视频地址：<a href='http://%1' style='text-decoration:none; "
              "color:#FFD700;'>%1</a>").arg(video);
  m_videoAddress->setText(formattedVideoAddress);
  m_videoAddress->setOpenExternalLinks(true);
  m_deviceRemark->setText("设备备注：" + remark);
  m_creationTime->setText("创建时间：" + time);
}

// 更新进入车辆数
void Index::setEnterCar(const QString &enterCar)
{
  if (m_enterCar.isNull()) { return; }
  m_enterCar->setText("最近一小时进入车辆数：" + enterCar);
}

// 更新饼图
void Index::updatePieChart(int close, int open) {
    m_pieChart->removeAllSeries();
    QPieSeries *series = new QPieSeries();

    QPieSlice *sliceClose = series->append(QString("封闭(%1)(%2%)").arg(close).arg((close * 100.0) / (close + open), 0, 'f', 1), close);
    sliceClose->setColor(QColor(0xe74c3c));
    sliceClose->setLabelVisible(true);
    sliceClose->setLabelColor(Qt::white);

    QPieSlice *sliceOpen = series->append(QString("放行(%1)(%2%)").arg(open).arg((open * 100.0) / (close + open), 0, 'f', 1), open);
    sliceOpen->setColor(QColor(0x2ecc71));
    sliceOpen->setLabelVisible(true);
    sliceOpen->setLabelColor(Qt::white);

    series->setLabelsPosition(QPieSlice::LabelOutside);
    m_pieChart->addSeries(series);
    m_pieChart->legend()->setVisible(false);
}

// 刷新日志
void Index::onLogUpdated(const QStringList &logLines) {
  ControlLog::onLogUpdated(logLines, controlLogTextEdit);
}

void Index::onManagerButtonClicked() {
  qDebug() << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
           << "管理页面按钮被点击";
  ControlLog::writeLog("[admin]", "管理页面按钮被点击", 0);
  if (readLogThread) {
    readLogThread->stopThread();
  }
  Manager *managerWindow = new Manager();
  managerWindow->show();
  close();
}

void Index::onExitButtonClicked() {
  qDebug() << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
           << "退出系统按钮被点击";
  ControlLog::writeLog("[admin]", "退出系统按钮被点击", 0);
  if (readLogThread) {
    readLogThread->stopThread();
  }
  close();
}

// 刷新视频
void Index::onRefreshVideoClicked() {
  qDebug() << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") << "刷新视频按钮被点击";
  // 获取输入框内容
  QString inputContent = videoInputEdit->text();
  // 写入日志
  // ControlLog::writeLog("用户", "视频加载：" + inputContent , 0);
  
  // 解析输入字符串
  QStringList numberStrings = inputContent.split(' ', Qt::SkipEmptyParts);
  QVector<int> numbers;
  
  // 验证格式是否正确
  bool formatCorrect = true;
  
  // 1. 处理不足8个数字的情况，不足位按0算
  if (numberStrings.size() > 8) {
    formatCorrect = false;
  } else {
    // 2. 验证所有数字在0-99范围内
    for (const QString &str : numberStrings) {
      bool ok;
      int num = str.toInt(&ok);
      if (!ok || num < 0 || num > 99) {
        formatCorrect = false;
        break;
      }
      numbers.append(num);
    }
    
    if (formatCorrect) {
      // 3. 如果不足8个数字，用0填充
      while (numbers.size() < 8) {
        numbers.append(0);
      }
      
      // 4. 检查非零数字是否互不相等
      QSet<int> nonZeroNumbers;
      for (int num : numbers) {
        if (num != 0) {
          if (nonZeroNumbers.contains(num)) {
            formatCorrect = false;
            break;
          }
          nonZeroNumbers.insert(num);
        }
      }
    }
  }
  
  if (formatCorrect) {
    // 格式正确，打印debug测试语句
    qDebug() << "解析成功，数字数组为:";
    QString debugOutput = "";
    for (int num : numbers) {
      debugOutput += QString::number(num) + " ";
    }
    qDebug() << debugOutput.trimmed();
    
    // 先清除8个视频副窗中所有的旧视频
    QWidget** videoCons[8] = {&videoCon1, &videoCon2, &videoCon3, &videoCon4, &videoCon5, &videoCon6, &videoCon7, &videoCon8};
    
    for (int i = 0; i < 8; i++) {
      // 关闭当前副窗中的视频预览
      CameraManager::GetInstance()->closeCameraPreview((HWND)(*videoCons[i])->winId());
      
      // 清理当前视频副窗内容
      QList<QWidget*> children = (*videoCons[i])->findChildren<QWidget*>();
      foreach(QWidget *child, children) {
        delete child;
      }
      
      // 添加一个空白标签来覆盖原有的视频画面
      QLabel *blankLabel = new QLabel(*videoCons[i]);
      blankLabel->setStyleSheet("background-color: #0f214f; border: none;");
      blankLabel->setAlignment(Qt::AlignCenter);
      blankLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
      (*videoCons[i])->layout()->addWidget(blankLabel);
    }
    
    // 将解析出的数字对应的设备视频放到8个视频副窗中
    
    for (int i = 0; i < 8; i++) {
      int deviceId = numbers[i];
      
      // 数字0表示跳过该副窗格，不做显示
      
      // 数字0表示跳过该副窗格，不做显示
      if (deviceId == 0) {
        // 可以添加一个提示标签，显示"未使用"
        QLabel *emptyLabel = new QLabel("未使用", *videoCons[i]);
        emptyLabel->setAlignment(Qt::AlignCenter);
        emptyLabel->setStyleSheet("background-color: #2a2a2a; color: #666666;");
        (*videoCons[i])->layout()->addWidget(emptyLabel);
        continue;
      }
      
      // 根据设备ID查找设备（注意：设备映射的键格式为"t_"+deviceCode）
      QString deviceKey = "t_" + QString::number(deviceId);
      if (devices.contains(deviceKey)) {
        turnstile *device = devices.value(deviceKey);
        QString ip = device->videoIP();
        
        // 使用CameraManager在对应的视频副窗中显示视频
        bool ret = CameraManager::GetInstance()->openCameraPreview(ip, 8000, "admin", "BJjywz12.3", (HWND)(*videoCons[i])->winId(), 0);
        
        if (ret) {
          qDebug() << "视频副窗" << (i+1) << "打开成功: " << device->deviceCode() << " " << device->deviceName();
          ControlLog::writeLog("system", "视频副窗" + QString::number(i+1) + "监控成功: " + device->deviceCode() + " " + device->deviceName(), 1);
        } else {
          qDebug() << "视频副窗" << (i+1) << "打开失败: " << device->deviceCode() << " " << device->deviceName();
          ControlLog::writeLog("system", "视频副窗" + QString::number(i+1) + "监控失败: " + device->deviceCode() + " " + device->deviceName(), 2);
          
          // 添加失败提示标签
          QLabel *errorLabel = new QLabel("监控失败", *videoCons[i]);
          errorLabel->setAlignment(Qt::AlignCenter);
          errorLabel->setStyleSheet("background-color: #2a2a2a; color: #ff4444;");
          (*videoCons[i])->layout()->addWidget(errorLabel);
        }
      } else {
        qDebug() << "未找到设备ID: " << deviceKey;
        ControlLog::writeLog("system", "未找到设备ID: " + deviceKey, 2);
        
        // 添加未找到设备提示标签
        QLabel *notFoundLabel = new QLabel("设备未找到", *videoCons[i]);
        notFoundLabel->setAlignment(Qt::AlignCenter);
        notFoundLabel->setStyleSheet("background-color: #2a2a2a; color: #ff4444;");
        (*videoCons[i])->layout()->addWidget(notFoundLabel);
      }
    }
  } else {
    // 格式不正确，回写提示信息
    videoInputEdit->setText("格式不正确，见左侧日志输出");
    // 记录日志
    ControlLog::writeLog("system", "键入格式不正确，构成应该为，像\"3 2 5 9 21 20 8 7\"这样的一个字符串，由0-99不同的8个数字组成（0除外），每个数字用空格分开。不足8个时，不足位按0算", 1);
  }
}

Index::~Index() {
    if (readLogThread) {
        readLogThread->stopThread();
        delete readLogThread;
    }
    if (m_floatingWindows) {
        delete m_floatingWindows;
        m_floatingWindows = nullptr;
    }
}
