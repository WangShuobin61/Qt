#include "index.h"
#include "manager.h"
#include "map.h"
#include "mvcamera.h"
#include "networker.h"
#include "weather.h"
#include <QApplication>
#include <QDebug>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QScreen>
#include <QTimer>
#include <QVBoxLayout>
#include <QtCharts>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QDateTimeAxis>
#include <QtCharts/QValueAxis>
#include <QDateTime>

Index::Index(QWidget *parent)
    : BaseWindow(parent), m_deviceName(nullptr), m_deviceCode(nullptr),
      m_deviceLocation(nullptr), m_deviceAddress(nullptr),
      m_videoAddress(nullptr), m_deviceRemark(nullptr),
      m_creationTime(nullptr) {
  setWindowTitle("匝道口综合管控平台");
  setWindowSizeAndPosition(true); // 设置窗口大小并最大化
  // 清除所有实例
  turnstile::deleteAllInstances();
  // 加载数据库数据，重新实例化对象
  devices = turnstile::loadFromDatabase();
  qDebug() << "已加载设备数量:" << devices.size();
  setupUI();
}

Index::DeviceInfo Index::getDeviceInfoByID(const QString &deviceID) {
  DeviceInfo info;
  turnstile *device = devices.value(deviceID, nullptr);
  QString originalName = device ? device->deviceName() : "未知设备";
  info.deviceName =
      originalName.length() > 11 ? originalName.left(11) + "..." : originalName;
  info.deviceCode = device ? device->deviceCode() : "未知编码";
  info.position =
      device ? QString("%1,%2").arg(device->x()).arg(device->y()) : "未知位置";
  info.deviceAddress =
      device
          ? QString("%1:%2").arg(device->deviceIP()).arg(device->devicePort())
          : "未知地址";
  info.videoAddress =
      device ? QString("%1:%2").arg(device->videoIP()).arg(device->videoPort())
             : "未知视频地址";
  QString originalRemark = device ? device->remark() : "无备注";
  info.remark = originalRemark.length() > 11 ? originalRemark.left(11) + "..."
                                             : originalRemark;
  info.creationTime =
      device ? device->creationTime().toString("yyyy-MM-dd hh:mm:ss")
             : "未知时间";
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
      weather->setWeatherInfo("28", "65%", "3级", "东南风", "1500", "0.8", "关闭", "关闭");
      //weather->setWeatherIcon(":/resources/weather/clear_day.png");
      this->leftLayout->addWidget(weather,15); // 设置拉伸因子为15，将天气部件添加到左侧区域
    }

    // 第二个格子：封闭放行饼图容器（占35%）
    if (i == 1) {
      // 创建饼图容器
      QGroupBox *chartContainer = new QGroupBox("封闭/放行统计", leftContainer);
      chartContainer->setStyleSheet(
          "QGroupBox { border: 1px solid #2c3c76; border-radius: 3px; margin-top: 10px; color: white; font-size: 14px; font-weight: bold; background: transparent; }"
          "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 3px 0 3px; }");
      QVBoxLayout *chartLayout = new QVBoxLayout(chartContainer);
      chartLayout->setSpacing(5);
      chartLayout->setContentsMargins(0, 0, 0, 0);

      // 创建图例数据
      QPieSeries *series = new QPieSeries();

      // 添加图例数据
      QPieSlice *sliceClose = series->append("匝道封闭", 35);
      sliceClose->setColor(QColor(0xe74c3c)); // 红色
      sliceClose->setLabelVisible(true);

      QPieSlice *sliceOpen = series->append("匝道放行", 65);
      sliceOpen->setColor(QColor(0x2ecc71)); // 绿色
      sliceOpen->setLabelVisible(true);

      // 设置饼图标签样式
      series->setLabelsVisible(false);
      series->setLabelsPosition(QPieSlice::LabelOutside);

      // 创建图表
      QChart *chart = new QChart(); // 设置图表大小
      chart->addSeries(series);     // 设置图表大小
      chart->setTitleFont(QFont("微软雅黑", 10, QFont::Bold));
      chart->setTitleBrush(Qt::white);
      chart->legend()->setVisible(true); // 设置图例不可见
      chart->legend()->setAlignment(Qt::AlignBottom);
      chart->legend()->setLabelColor(Qt::white);
      chart->setBackgroundVisible(false); // 设置图表背景透明

      // 创建图表视图
      QChartView *chartView = new QChartView(chart);
      chartView->setRenderHint(QPainter::Antialiasing);
      chartView->setStyleSheet("background: transparent; border: none;");

      // 添加组件到布局
      chartLayout->addWidget(chartView);

      // 设置饼图容器比例
      chartContainer->setSizePolicy(QSizePolicy::Expanding,
                                    QSizePolicy::Expanding);
      QHBoxLayout *chartWrapperLayout = new QHBoxLayout();
      chartWrapperLayout->addWidget(chartContainer, 20);

      leftLayout->addWidget(chartContainer, 35); // 调整饼图区域比例为35%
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

      QLabel *dailyLabel = new QLabel("今日车流量：--", chartContainer);
      dailyLabel->setStyleSheet("color: white; font-size: 12px;");
      chartLayout->addWidget(dailyLabel);

      // // 创建折线图
      // QLineSeries *series = new QLineSeries();
      // series->setName("车流量趋势");

      // // 添加示例数据 (时间, 车流量)
      // QDateTime now = QDateTime::currentDateTime();
      // series->append(now.addSecs(-3600).toMSecsSinceEpoch(), 120);
      // series->append(now.addSecs(-3000).toMSecsSinceEpoch(), 150);
      // series->append(now.addSecs(-2400).toMSecsSinceEpoch(), 90);
      // series->append(now.addSecs(-1800).toMSecsSinceEpoch(), 210);
      // series->append(now.addSecs(-1200).toMSecsSinceEpoch(), 180);
      // series->append(now.addSecs(-600).toMSecsSinceEpoch(), 240);
      // series->append(now.toMSecsSinceEpoch(), 190);

      // // 创建图表并添加系列
      // QChart *chart = new QChart();
      // chart->addSeries(series);
      // //chart->setTitle("车流量趋势图");
      // chart->setBackgroundBrush(QBrush(QColor(24, 35, 79)));
      // chart->setTitleBrush(QBrush(Qt::white));
      // chart->legend()->setLabelColor(Qt::white);

      // // 创建坐标轴
      // QDateTimeAxis *axisX = new QDateTimeAxis();
      // axisX->setFormat("HH:mm");
      // axisX->setTitleText("时间");
      // axisX->setLabelsColor(Qt::white);
      // axisX->setTitleBrush(QBrush(Qt::white));
      // chart->addAxis(axisX, Qt::AlignBottom);
      // series->attachAxis(axisX);

      // QValueAxis *axisY = new QValueAxis();
      // axisY->setTitleText("车流量");
      // axisY->setLabelsColor(Qt::white);
      // axisY->setTitleBrush(QBrush(Qt::white));
      // axisY->setMin(0);
      // chart->addAxis(axisY, Qt::AlignLeft);
      // series->attachAxis(axisY);

      // // 创建图表视图并添加到布局
      // QChartView *chartView = new QChartView(chart, chartContainer);
      // chartView->setRenderHint(QPainter::Antialiasing);
      // chartView->setStyleSheet("border: 1px solid red;");
      // chartView->setMinimumHeight(200);
      // chartLayout->addWidget(chartView);

      // 添加弹性空间使内容靠上
      chartLayout->addStretch();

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
     
      QTextEdit *controlLogTextEdit = new QTextEdit(chartContainer);
      controlLogTextEdit->setReadOnly(true);
      controlLogTextEdit->setStyleSheet("background-color: #18234F; color: white; border: 1px solid #0f214f; padding: 5px;");
      controlLogTextEdit->setMinimumHeight(100);
      chartLayout->addWidget(controlLogTextEdit);
      controlLogTextEdit->append("··[2025/07/27 14:52:58]<system>:系统启动");
      controlLogTextEdit->append("··[2025/07/27 14:53:12]<system>:用户尝试登录失败，密码错误");
      controlLogTextEdit->append("··[2025/07/27 14:53:21][admin]:用户admin登录成功");
      controlLogTextEdit->append("··[2025/07/27 14:54:15][admin]:设备”t_1“被选中");
      controlLogTextEdit->append("··[2025/07/27 14:54:17][admin]:开放匝道按钮被点击，受指令影响设备有”t_1“");
      controlLogTextEdit->append("··[2025/07/27 14:54:30]<t_1>:error04，通信失败");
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
  leftContainer1->setStyleSheet("border: 1px solid #2c3c76;");
  QVBoxLayout *leftLayout = new QVBoxLayout(leftContainer1);
  leftLayout->setContentsMargins(0, 0, 0, 0);
  Map *mapWidget = new Map(leftContainer1);
  mapWidget->scale(0.5, 0.5); // 设置缩放
  mapWidget->centerOn(
      mapWidget->mapToScene(mapWidget->viewport()->rect().center()) +
      QPointF(700, -260)); // 使用视图坐标系进行偏移
  leftLayout->addWidget(mapWidget);
  topLayout->addWidget(leftContainer1, 1);

  // 右侧主视频容器
  QWidget *rightContainer1 = new QWidget(topContainer);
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

  // 创建8个视频容器
  for (int i = 0; i < 8; i++) {
  QWidget *videoCon = new QWidget(gridContainer);
  videoCon->setObjectName(QString("videoCon%1").arg(i + 1));
  videoCon->setStyleSheet("border: 1px solid #2c3c76;");
  
  // 添加视频加载失败提示文字
  QVBoxLayout *layout = new QVBoxLayout(videoCon);
  layout->setSpacing(2); // 减小控件间距
  layout->addStretch(); // 上部弹性空间
  
  QLabel *label = new QLabel("视频加载失败", videoCon);
  label->setAlignment(Qt::AlignCenter);
  label->setStyleSheet("color: white; font-size:16px; border: 1px solid #0f214f;");
  layout->addWidget(label);
  
  // 添加错误信息行
  QLabel *errorLabel = new QLabel("错误：404", videoCon);
  errorLabel->setAlignment(Qt::AlignCenter);
  errorLabel->setStyleSheet("color: white; font-size: 14px; border: 1px solid #0f214f;");
  layout->addWidget(errorLabel);
  
  layout->addStretch(); // 下部弹性空间
  int row = i / 4;
  int col = i % 4;
  gridLayout->addWidget(videoCon, row, col);
  }

  bottomLayout->addWidget(gridContainer);
  // 下半部分可以留空或添加其他内容
  centerLayout->addWidget(bottomContainer, 1); // 下半部分占50%
  contentLayout->addWidget(centerContainer, 70); // 中间容器占70%

  // 右侧容器（占10%）
  QWidget *rightContainer = new QWidget(contentContainer);
  QVBoxLayout *rightLayout = new QVBoxLayout(rightContainer);
  rightLayout->setSpacing(10);
  rightLayout->setContentsMargins(0, 0, 0, 0);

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
  QVBoxLayout *listLayout = new QVBoxLayout(listWidget);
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
  m_deviceName = new QLabel("设备名称：" + info.deviceName, rightCell1);
  m_deviceCode = new QLabel("设备编码：" + info.deviceCode, rightCell1);
  m_deviceLocation = new QLabel("设备位置：" + info.position, rightCell1);
  m_deviceAddress = new QLabel("设备地址：" + info.deviceAddress, rightCell1);
  m_videoAddress = new QLabel("视频地址：" + info.videoAddress, rightCell1);
  m_deviceRemark = new QLabel("设备备注：" + info.remark, rightCell1);
  m_creationTime = new QLabel("创建时间：" + info.creationTime, rightCell1);

  QVector<QLabel *> deviceLabels = {
      m_deviceName,   m_deviceCode,   m_deviceLocation, m_deviceAddress,
      m_videoAddress, m_deviceRemark, m_creationTime};
  for (QLabel *label : deviceLabels) {
    label->setStyleSheet(deviceStyle);
    label->setMinimumHeight(20);
    deviceListLayout->addWidget(label);
  }

  // 初始化设备信息显示
  setDeviceInfo(initialDeviceInfo.deviceName, initialDeviceInfo.deviceCode,
                initialDeviceInfo.position, initialDeviceInfo.deviceAddress,
                initialDeviceInfo.videoAddress, initialDeviceInfo.remark,
                initialDeviceInfo.creationTime);

  // 分割线 我是一条分割线
  QFrame *divider = new QFrame();
  divider->setFrameShape(QFrame::HLine);
  divider->setStyleSheet("background-color: #2c3c76; margin:5px 0;");

  deviceListLayout->addWidget(divider);
  deviceListLayout->addWidget(scrollArea); // 将滚动区域添加到垂直布局
  scrollArea->setWidget(listWidget); // 将设备列表添加到滚动区域

  for (auto it = devices.begin(); it != devices.end(); ++it) {
    turnstile *ts = it.value();
    QCheckBox *checkBox = new QCheckBox(ts->deviceName());
    checkBox->setStyleSheet(
        // 设置整个复选框的样式（文本颜色和内边距）
        "QCheckBox { color: white; padding: 3px; }"

        // 设置复选框指示器（小方框）的默认样式
        "QCheckBox::indicator {"
        "    width: 12px;"
        "    height: 12px;"
        "    border: 1px solid #5b6996;" // 边框
        "    border-radius: 2px;"
        "}"

        // 设置复选框选中状态的样式
        "QCheckBox::indicator:checked {"
        "    background-color: #c8cce7;" // 浅蓝色填充
        "    border: 1px solid #fffdd7;" // 保持深蓝色边框
        "}");                            // 复选样式

    checkBox->setProperty("deviceId", it.key());                 // 存储设备ID
    checkBox->setProperty("devicePtr", QVariant::fromValue(ts)); // 存储设备指针
    listLayout->addWidget(checkBox);
    deviceCheckboxes.append(checkBox);
    // 初始化复选框状态
    // checkBox->setChecked(true);
    // 连接复选框状态变化信号
    connect(checkBox, &QCheckBox::stateChanged, this,
            &Index::onDeviceCheckboxChanged);
  }
  listLayout->addStretch(); // 底部添加弹性空间

  // 第二行占30% - 设备控制区域
  QWidget *deviceControlContainer = new QWidget(rightContainer);
  deviceControlContainer->setStyleSheet("border: 1px solid #2c3c76;");
  QVBoxLayout *deviceControlLayout = new QVBoxLayout(deviceControlContainer);
  deviceControlLayout->setSpacing(10);
  deviceControlLayout->setContentsMargins(10, 10, 10, 10);

  // 添加设备控制标题
  QLabel *deviceControlTitle = new QLabel("设备控制", deviceControlContainer);
  deviceControlTitle->setStyleSheet(
      "color: white; font-weight: bold; font-size: 12px; border: 1px solid "
      "#0f214f;");
  deviceControlTitle->setAlignment(Qt::AlignCenter);
  deviceControlLayout->addWidget(deviceControlTitle);

  // 添加分割线
  QFrame *divider2 = new QFrame(deviceControlContainer);
  divider2->setFrameShape(QFrame::HLine);
  divider2->setFrameShadow(QFrame::Sunken);
  divider2->setStyleSheet("background-color: #2c3c76;");
  deviceControlLayout->addWidget(divider2);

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
  deviceControlLayout->addStretch(); // 添加垂直弹性空间
  rightLayout->addWidget(deviceControlContainer, 2);

  // 第三行占10% - 容纳两个按钮
  QWidget *buttonRow = new QWidget(rightContainer);
  QHBoxLayout *buttonRowLayout = new QHBoxLayout(buttonRow);
  buttonRowLayout->setSpacing(5);
  buttonRowLayout->setContentsMargins(5, 5, 5, 5);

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
  rightLayout->addWidget(buttonRow, 1);

  contentLayout->addWidget(rightContainer, 15);
  contentLayout->addItem(
      new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum));

  mainLayout->addWidget(contentContainer, 1);

  // 为所有按钮设置动画
  QList<QPushButton *> allButtons = {
      managerButton,     exitButton,     selectAllButton, invertSelectionButton,
      deselectAllButton, openRampButton, closeRampButton, openAllButton,
      openLightBtn,      closeLightBtn,  startCallBtn,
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
}

void Index::onManagerButtonClicked() {
  qDebug() << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
           << "管理页面按钮被点击";
  Manager *managerWindow = new Manager();
  managerWindow->show();
  close();
}

void Index::onExitButtonClicked() {
  qDebug() << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
           << "退出系统按钮被点击";
  close();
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
  networker net;
  for (turnstile *device : selectedDevices.values()) {
    // device->openRamp(); // 假设turnstile类有此方法
    qDebug() << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
             << "开放匝道: " << device->deviceCode() << device->deviceName();
    QString ip = device->deviceIP();
    int port = device->devicePort();
    bool success = net.sendCommand(ip, port, QByteArray("A"));
    if (success) {
      qDebug() << "发送开门命令成功:" << ip << port;
    } else {
      qDebug() << "发送开门命令失败:" << ip << port;
    }
  }
}

// 关闭匝道按钮实现
void Index::onCloseRampClicked() {
  networker net;
  for (turnstile *device : selectedDevices.values()) {
    // device->closeRamp(); // 假设turnstile类有此方法
    qDebug() << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
             << "关闭匝道: " << device->deviceCode() << device->deviceName();
    QString ip = device->deviceIP();
    int port = device->devicePort();
    bool success = net.sendCommand(ip, port, QByteArray("B"));
    if (success) {
      qDebug() << "发送关门命令成功:" << ip << port;
    } else {
      qDebug() << "发送关门命令失败:" << ip << port;
    }
  }
}

// 视频窗口
void VideoWindow::resizeEvent(QResizeEvent *event) {
  QSize newSize = event->size();
  newSize.setHeight(newSize.width() * 9 / 16); // 保持16:9比例
  if (newSize != event->size()) {
    resize(newSize);
    return;
  }
  QWidget::resizeEvent(event);
}

// 打开视频
void Index::onOpenAllClicked() {
  if (lastSelectedDeviceID.isEmpty()) {
    qDebug() << "未选择设备";
    return;
  }

  turnstile *device = devices.value(lastSelectedDeviceID);
  if (!device) {
    qDebug() << "设备不存在";
    return;
  }

  QString videoAddress =
      QString("%1:%2").arg(device->videoIP()).arg(device->videoPort());
  QStringList parts = videoAddress.split(":");
  if (parts.size() != 2) {
    qDebug() << "视频地址格式错误";
    return;
  }

  QString ip = parts[0];
  int port = parts[1].toInt();
  qDebug() << ip << port;

  // // 登录设备
  // bool loginSuccess = mvcamera::GetInstance()->login(ip, 8000, "admin",
  // "BJjywz12.3"); if (!loginSuccess) {
  //     qDebug() << "登录失败";
  //     return;
  // }

  // // 创建视频窗口
  // VideoWindow *videoWindow = new VideoWindow();
  // videoWindow->setWindowTitle("视频播放");
  // videoWindow->resize(800, 450);
  // videoWindow->setMinimumSize(400, 225);
  // videoWindow->show();

  // // 开始播放视频
  // mvcamera::GetInstance()->startPlay(0, (int)videoWindow->winId());
}
void Index::onOpenLightClicked() { qDebug() << "打开灯光按钮被点击"; }
void Index::onCloseLightClicked() { qDebug() << "关闭灯光按钮被点击"; }
void Index::onStartCallClicked() { qDebug() << "进行通话按钮被点击"; }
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

    DeviceInfo info =
        getDeviceInfoByID(lastSelectedDeviceID); // 根据设备ID获取设备信息
    setDeviceInfo(info.deviceName, info.deviceCode, info.position,
                  info.deviceAddress, info.videoAddress, info.remark,
                  info.creationTime); // 更新设备基本信息
  } else {
    selectedDevices.remove(deviceId); // 从选中设备列表中移除设备
  }
}

void Index::setDeviceInfo(const QString &name, const QString &code,
                          const QString &location, const QString &address,
                          const QString &video, const QString &remark,
                          const QString &time) {
  if (m_deviceName.isNull() || m_deviceCode.isNull() ||
      m_deviceLocation.isNull() || m_deviceAddress.isNull() ||
      m_videoAddress.isNull() || m_deviceRemark.isNull() ||
      m_creationTime.isNull()) {
    qCritical() << "设备信息标签未正确初始化！";
    return;
  }
  m_deviceName->setText("设备名称：" + name);
  m_deviceCode->setText("设备编码：" + code);
  m_deviceLocation->setText("设备位置：" + location);
  QString formattedDeviceAddress =
      QString("设备地址：<a href='http://%1' "
              "style='text-decoration:none;color:#FFD700;'>%1</a>")
          .arg(address);
  m_deviceAddress->setText(formattedDeviceAddress);
  QString formattedVideoAddress =
      QString("视频地址：<a href='http://%1' style='text-decoration:none; "
              "color:#FFD700;'>%1</a>")
          .arg(video);
  m_videoAddress->setText(formattedVideoAddress);
  m_deviceRemark->setText("设备备注：" + remark);
  m_creationTime->setText("创建时间：" + time);
}
