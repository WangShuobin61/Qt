#include "horn_control.h"
#include <QDateTime>
#include <QTimer>
#include "index.h"
#include "turnstile.h"
#include "../gui/controllog.h"
#include "../network/networker.h"
#include "../member/database.h"

HornControl::HornControl(Index *parent) : QObject(parent), m_floatingWindow(nullptr),
    m_gridLayout(nullptr),
    m_textInput(nullptr),
    m_parentIndex(parent)
{
}

HornControl::~HornControl()
{
    closeFloatingWindow();
}

void HornControl::ui(QGroupBox *deviceControlContainer)
{
    // 如果悬浮窗口已存在，则先关闭它
    closeFloatingWindow();
    
    // 如果容器为空，直接返回
    if (!deviceControlContainer) {
        qDebug() << "错误：设备控制容器为空";
        return;
    }
    
    // 如果parentIndex为空，直接返回
    if (!m_parentIndex) {
        qDebug() << "错误：父窗口指针为空，无法获取选中设备";
        return;
    }
    
    // 创建悬浮窗口，作为deviceControlContainer的子窗口
    m_floatingWindow = new QGroupBox("语音控制", deviceControlContainer);
    m_floatingWindow->setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    m_floatingWindow->setStyleSheet(
    "QGroupBox {"
    "    background-color: rgba(24, 35, 79, 1); "
    "    border-radius: 5px; "
    "    border: 1px solid #2c3c76;"
    "    color: white;"
    "    font-size: 14px;"
    "    font-weight: bold;"
    //"    padding-top: 30px;"
    "}");
    
    // 获取deviceControlContainer的大小，并设置悬浮窗口大小
    QSize containerSize = deviceControlContainer->size();
    m_floatingWindow->resize(containerSize.width(), containerSize.height());
    
    // 将悬浮窗口居中显示
    m_floatingWindow->move(
        (containerSize.width() - m_floatingWindow->width()) / 2,
        (containerSize.height() - m_floatingWindow->height()) / 2
    );
    
    // 创建网格布局
    m_gridLayout = new QGridLayout(m_floatingWindow);
    m_gridLayout->setSpacing(10);
    m_gridLayout->setContentsMargins(20, 20, 20, 20);
    
    // 创建按钮样式
    QString buttonStyle = "QPushButton {"
                         "    background-color: #4ea1fe;"
                         "    color: white;"
                         "    border: none;"
                         "    padding: 10px;"
                         "    font-size: 12px;"
                         "    border-radius: 5px;"
                         "}"
                         "QPushButton:hover {"
                         "    background-color: #3a8ae0;"
                         "}"
                         "QPushButton:pressed {"
                         "    background-color: #2a7acd;"
                         "}";
    
    // 创建输入框样式
    QString lineEditStyle = "QLineEdit {"
                          "    background-color: #1e1e2f;"
                          "    color: white;"
                          "    border: 1px solid #2c3c76;"
                          "    padding: 8px;"
                          "    font-size: 12px;"
                          "    border-radius: 5px;"
                          "}";
    
    // 创建所有按钮
    QPushButton *openHornButton = new QPushButton("开启喇叭", m_floatingWindow);
    QPushButton *closeHornButton = new QPushButton("关闭喇叭", m_floatingWindow);
    QPushButton *startIntercomButton = new QPushButton("语音对讲", m_floatingWindow);
    QPushButton *stopIntercomButton = new QPushButton("关闭对讲", m_floatingWindow);
    QPushButton *loopPlayButton = new QPushButton("循环播放", m_floatingWindow);
    QPushButton *stopLoopButton = new QPushButton("停止循环", m_floatingWindow);
    QPushButton *backButton = new QPushButton("返回", m_floatingWindow);
    
    // 创建单行输入框
    m_textInput = new QLineEdit(m_floatingWindow);
    m_textInput->setPlaceholderText("请输入音频");
    m_textInput->setStyleSheet(lineEditStyle);
    
    // 设置所有按钮样式
    openHornButton->setStyleSheet(buttonStyle);
    closeHornButton->setStyleSheet(buttonStyle);
    startIntercomButton->setStyleSheet(buttonStyle);
    stopIntercomButton->setStyleSheet(buttonStyle);
    loopPlayButton->setStyleSheet(buttonStyle);
    stopLoopButton->setStyleSheet(buttonStyle);
    backButton->setStyleSheet(buttonStyle);
    
    // 添加控件到网格布局（4行2列）
    m_gridLayout->addWidget(openHornButton, 0, 0);
    m_gridLayout->addWidget(startIntercomButton, 0, 1);
    m_gridLayout->addWidget(closeHornButton, 1, 0);
    m_gridLayout->addWidget(stopIntercomButton, 1, 1);
    m_gridLayout->addWidget(loopPlayButton, 2, 0);
    m_gridLayout->addWidget(m_textInput, 2, 1);
    m_gridLayout->addWidget(stopLoopButton, 3, 0);
    m_gridLayout->addWidget(backButton, 3, 1);
    
    // 连接信号和槽
    connect(openHornButton, &QPushButton::clicked, this, &HornControl::onOpenHornClicked);
    connect(closeHornButton, &QPushButton::clicked, this, &HornControl::onCloseHornClicked);
    connect(startIntercomButton, &QPushButton::clicked, this, &HornControl::onStartIntercomClicked);
    connect(stopIntercomButton, &QPushButton::clicked, this, &HornControl::onStopIntercomClicked);
    connect(loopPlayButton, &QPushButton::clicked, this, &HornControl::onLoopPlayClicked);
    connect(stopLoopButton, &QPushButton::clicked, this, &HornControl::onStopLoopClicked);
    connect(backButton, &QPushButton::clicked, this, &HornControl::onBackClicked);
    
    // 显示悬浮窗口
    m_floatingWindow->show();
}

void HornControl::closeFloatingWindow()
{
    if (m_floatingWindow) {
        // 添加100毫秒延迟后关闭窗口
        QTimer::singleShot(100, [this]() {
            m_floatingWindow->hide();
            // 断开与父窗口的关联，确保删除时不会影响父窗口
            m_floatingWindow->setParent(nullptr);
            delete m_floatingWindow;
            m_floatingWindow = nullptr;
            m_gridLayout = nullptr;
            m_textInput = nullptr;
        });
    }
}
// 开启喇叭
void HornControl::onOpenHornClicked()
{
 if (!m_parentIndex) {
        qDebug() << "开启喇叭按钮被点击，但父窗口指针为空";
        ControlLog::writeLog("[admin]", "开启喇叭按钮被点击，但父窗口指针为空", 1);
        return;
    }
    
    // 获取选中设备
    const QMap<QString, turnstile*>& selectedDevices = m_parentIndex->getSelectedDevices();
    if (selectedDevices.isEmpty()) {
        qDebug() << "开启喇叭按钮被点击，但没有选中任何设备";
        ControlLog::writeLog("[admin]", "开启喇叭按钮被点击，但没有选中任何设备", 1);
        return;
    }
    
    qDebug() << "开启喇叭按钮被点击";
    ControlLog::writeLog("[admin]", "开启喇叭按钮被点击", 1);
    
    // 创建networker实例
    networker net;
    
    // 为每个选中的设备单独发送命令
    for (auto it = selectedDevices.constBegin(); it != selectedDevices.constEnd(); ++it) {
        const QString &deviceKey = it.key();
        turnstile* device = it.value();
        if (device) {
            QString ip = device->deviceIP();
            QString deviceCode = device->deviceCode();
            QString deviceName = device->deviceName();
            int port = device->devicePort();
            
            qDebug() << "开启喇叭按钮被点击，影响设备ip: " << ip 
                     << "，设备编号: " << deviceCode 
                     << "，设备名: " << deviceName;
            
            // 创建database实例
            database db;
            if(db.initDatabase()) {
                // 只更新speaker_status字段，其他字段保持不变
                // 关闭喇叭，设置为"0"
                db.updateSensorInfo(device->deviceCode(),
                                  "__NO_CHANGE__", // weather不更新
                                  -999.0,          // temperature不更新
                                  -1.0,            // humidity不更新
                                  -1.0,            // wind_speed不更新
                                  "__NO_CHANGE__", // wind_direction不更新
                                  -1,              // visibility不更新
                                  -1.0,            // rainfall不更新
                                  "__NO_CHANGE__", // gate_status不更新
                                  "__NO_CHANGE__", // light_status不更新
                                  "1",             // 只更新speaker_status为"1"（开启喇叭）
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
                    ControlLog::writeLog("[admin]", "开启喇叭命令发送给设备: " + device->deviceCode() + " " + device->deviceName() + " 成功", 1);
                } else {
                    qDebug() << "命令发送失败:" << error;
                    ControlLog::writeLog("[admin]", "开启喇叭命令发送给设备: " + device->deviceCode() + " " + device->deviceName() + " 失败", 1);
                }
            });
            
            // 发送命令（字节"E"表示开启喇叭）
            net.sendCommand(ip, port, QByteArray("E"));
            
            ControlLog::writeLog("[admin]", "开启喇叭按钮被点击，影响设备编号: " + deviceCode + "，设备名: " + deviceName + "，设备ip: " + ip, 1);
        }
    }
    m_parentIndex->refreshDeviceList();
}
// 关闭喇叭
void HornControl::onCloseHornClicked()
{
    if (!m_parentIndex) {
        qDebug() << "关闭喇叭按钮被点击，但父窗口指针为空";
        ControlLog::writeLog("[admin]", "关闭喇叭按钮被点击，但父窗口指针为空", 1);
        return;
    }
    
    // 获取选中设备
    const QMap<QString, turnstile*>& selectedDevices = m_parentIndex->getSelectedDevices();
    if (selectedDevices.isEmpty()) {
        qDebug() << "关闭喇叭按钮被点击，但没有选中任何设备";
        ControlLog::writeLog("[admin]", "关闭喇叭按钮被点击，但没有选中任何设备", 1);
        return;
    }
    
    qDebug() << "关闭喇叭按钮被点击";
    ControlLog::writeLog("[admin]", "关闭喇叭按钮被点击", 1);
    
    // 创建networker实例
    networker net;
    
    // 为每个选中的设备单独发送命令
    for (auto it = selectedDevices.constBegin(); it != selectedDevices.constEnd(); ++it) {
        const QString &deviceKey = it.key();
        turnstile* device = it.value();
        if (device) {
            QString ip = device->deviceIP();
            QString deviceCode = device->deviceCode();
            QString deviceName = device->deviceName();
            int port = device->devicePort();
            
            qDebug() << "关闭喇叭按钮被点击，影响设备ip: " << ip 
                     << "，设备编号: " << deviceCode 
                     << "，设备名: " << deviceName;
            
            // 创建database实例
            database db;
            if(db.initDatabase()) {
                // 只更新speaker_status字段，其他字段保持不变
                // 关闭喇叭，设置为"0"
                db.updateSensorInfo(device->deviceCode(),
                                  "__NO_CHANGE__", // weather不更新
                                  -999.0,          // temperature不更新
                                  -1.0,            // humidity不更新
                                  -1.0,            // wind_speed不更新
                                  "__NO_CHANGE__", // wind_direction不更新
                                  -1,              // visibility不更新
                                  -1.0,            // rainfall不更新
                                  "__NO_CHANGE__", // gate_status不更新
                                  "__NO_CHANGE__", // light_status不更新
                                  "0",             // 只更新speaker_status为"0"（关闭喇叭）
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
                    ControlLog::writeLog("[admin]", "关闭喇叭命令发送给设备: " + device->deviceCode() + " " + device->deviceName() + " 成功", 1);
                } else {
                    qDebug() << "命令发送失败:" << error;
                    ControlLog::writeLog("[admin]", "关闭喇叭命令发送给设备: " + device->deviceCode() + " " + device->deviceName() + " 失败", 1);
                }
            });
            
            // 发送命令（字节"F"表示关闭喇叭）
            net.sendCommand(ip, port, QByteArray("F"));
            
            ControlLog::writeLog("[admin]", "关闭喇叭按钮被点击，影响设备编号: " + deviceCode + "，设备名: " + deviceName + "，设备ip: " + ip, 1);
        }
    }
    m_parentIndex->refreshDeviceList();
}
// 开启对讲
void HornControl::onStartIntercomClicked()
{
    if (!m_parentIndex) {
        qDebug() << "开启对讲按钮被点击，但父窗口指针为空";
        ControlLog::writeLog("[admin]", "开启对讲按钮被点击，但父窗口指针为空", 1);
        return;
    }
    
    // 获取选中设备
    const QMap<QString, turnstile*>& selectedDevices = m_parentIndex->getSelectedDevices();
    if (selectedDevices.isEmpty()) {
        qDebug() << "开启对讲按钮被点击，但没有选中任何设备";
        ControlLog::writeLog("[admin]", "开启对讲按钮被点击，但没有选中任何设备", 1);
        return;
    }
    
    qDebug() << "开启对讲按钮被点击";
    ControlLog::writeLog("[admin]", "开启对讲按钮被点击", 1);
    
    // 创建networker实例
    networker net;
    
    // 为每个选中的设备单独发送命令
    for (auto it = selectedDevices.constBegin(); it != selectedDevices.constEnd(); ++it) {
        const QString &deviceKey = it.key();
        turnstile* device = it.value();
        if (device) {
            QString ip = device->deviceIP();
            QString deviceCode = device->deviceCode();
            QString deviceName = device->deviceName();
            int port = device->devicePort();
            
            qDebug() << "开启对讲按钮被点击，影响设备ip: " << ip 
                     << "，设备编号: " << deviceCode 
                     << "，设备名: " << deviceName;
            
            // 创建database实例
            database db;
            if(db.initDatabase()) {
                // 只更新speaker_status字段，其他字段保持不变
                // 开启对讲，设置为"99"
                db.updateSensorInfo(device->deviceCode(),
                                  "__NO_CHANGE__", // weather不更新
                                  -999.0,          // temperature不更新
                                  -1.0,            // humidity不更新
                                  -1.0,            // wind_speed不更新
                                  "__NO_CHANGE__", // wind_direction不更新
                                  -1,              // visibility不更新
                                  -1.0,            // rainfall不更新
                                  "__NO_CHANGE__", // gate_status不更新
                                  "__NO_CHANGE__", // light_status不更新
                                  "99",             // 只更新speaker_status为"99"（开启对讲）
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
                    ControlLog::writeLog("[admin]", "开启对讲命令发送给设备: " + device->deviceCode() + " " + device->deviceName() + " 成功", 1);
                } else {
                    qDebug() << "命令发送失败:" << error;
                    ControlLog::writeLog("[admin]", "开启对讲命令发送给设备: " + device->deviceCode() + " " + device->deviceName() + " 失败", 1);
                }
            });
            
            // 发送命令（字节"F"表示关闭喇叭）
            net.sendCommand(ip, port, QByteArray("F"));
            
            ControlLog::writeLog("[admin]", "开启对讲按钮被点击，影响设备编号: " + deviceCode + "，设备名: " + deviceName + "，设备ip: " + ip, 1);
        }
    }
    m_parentIndex->refreshDeviceList();
}
// 关闭对讲
void HornControl::onStopIntercomClicked(){onCloseHornClicked();}
// 循环播放
void HornControl::onLoopPlayClicked() {
  if (!m_parentIndex) {
    qDebug() << "循环播放按钮被点击，但父窗口指针为空";
    ControlLog::writeLog("[admin]", "循环播放按钮被点击，但父窗口指针为空", 1);
    return;
  }

  // 获取选中设备
  const QMap<QString, turnstile *> &selectedDevices =
      m_parentIndex->getSelectedDevices();
  if (selectedDevices.isEmpty()) {
    qDebug() << "循环播放按钮被点击，但没有选中任何设备";
    ControlLog::writeLog("[admin]", "循环播放按钮被点击，但没有选中任何设备",
                         1);
    return;
  }

  qDebug() << "循环播放按钮被点击";
  ControlLog::writeLog("[admin]", "循环播放按钮被点击", 1);

  // 创建networker实例
  networker net;

  // 为每个选中的设备单独发送命令
  for (auto it = selectedDevices.constBegin(); it != selectedDevices.constEnd();
       ++it) {
    const QString &deviceKey = it.key();
    turnstile *device = it.value();
    if (device) {
      QString ip = device->deviceIP();
      QString deviceCode = device->deviceCode();
      QString deviceName = device->deviceName();
      int port = device->devicePort();

      qDebug() << "循环播放按钮被点击，影响设备ip: " << ip
               << "，设备编号: " << deviceCode << "，设备名: " << deviceName;

      // 创建database实例
      database db;

      // 连接信号槽接收异步结果
      connect(&net, &networker::commandSent, this,
              [=](bool success, const QString &error) {
                if (success) {
                  qDebug() << "命令发送成功";
                  ControlLog::writeLog(
                      "[admin]",
                      "循环播放命令发送给设备: " + device->deviceCode() + " " +
                          device->deviceName() + " 成功",
                      1);
                } else {
                  qDebug() << "命令发送失败:" << error;
                  ControlLog::writeLog(
                      "[admin]",
                      "循环播放命令发送给设备: " + device->deviceCode() + " " +
                          device->deviceName() + " 失败",
                      1);
                }
              });
      // 读取单行输入框内容
      QString text = m_textInput ? m_textInput->text() : "";

      // 验证输入内容是否为1.mp3到9.mp3
      bool isValidFile = false;
      for (int i = 1; i <= 9; ++i) {
        if (text == QString("%1.mp3").arg(i)) {
          isValidFile = true;
          break;
        }
      }

      if (!isValidFile) {
        qDebug() << "输入内容不符合要求，必须是1.mp3到9.mp3中的一个";
        ControlLog::writeLog("[admin]",
                             "循环播放输入内容不符合要求: " + text +
                                 ", 必须是1.mp3到9.mp3中的一个",
                             1);
        return;
      }
      if (db.initDatabase()) {
        // 只更新speaker_status字段，其他字段保持不变
        // 从文件名中提取数字作为speaker_status的值
        QString status = text.split(".").first(); // 获取不带.mp3的部分
        db.updateSensorInfo(device->deviceCode(),
                            "__NO_CHANGE__", // weather不更新
                            -999.0,          // temperature不更新
                            -1.0,            // humidity不更新
                            -1.0,            // wind_speed不更新
                            "__NO_CHANGE__", // wind_direction不更新
                            -1,              // visibility不更新
                            -1.0,            // rainfall不更新
                            "__NO_CHANGE__", // gate_status不更新
                            "__NO_CHANGE__", // light_status不更新
                            status, // 只更新speaker_status为用户输入的数字
                            -1,     // enter_car不更新
                            "__NO_CHANGE__" // log_time不更新
        );
      } else {
        qDebug() << "数据库初始化失败，无法更新设备状态";
      }

      net.sendCommand(ip, port, QByteArray(text.toUtf8()));

      ControlLog::writeLog("[admin]",
                           "循环播放按钮被点击，影响设备编号: " + deviceCode +
                               "，设备名: " + deviceName + "，设备ip: " + ip,
                           1);
    }
  }
  m_parentIndex->refreshDeviceList();
}
// 关闭循环播放
void HornControl::onStopLoopClicked(){onCloseHornClicked();}

void HornControl::onBackClicked()
{
    qDebug() << "返回按钮被点击，关闭悬浮窗口";
    ControlLog::writeLog("[admin]", "返回按钮被点击，关闭悬浮窗口", 1);
    closeFloatingWindow();
}