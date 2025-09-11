#include "horn_control.h"
#include <QDateTime>
#include <QTimer>
#include "index.h"
#include "turnstile.h"
#include "../gui/controllog.h"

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
    m_floatingWindow = new QWidget(deviceControlContainer);
    m_floatingWindow->setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    m_floatingWindow->setStyleSheet("background-color: rgba(24, 35, 79, 1); border-radius: 5px; border: 1px solid #2c3c76;");
    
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
    
    // 为每个选中的设备单独输出一条日志
    for (auto it = selectedDevices.constBegin(); it != selectedDevices.constEnd(); ++it) {
        const QString &deviceKey = it.key();
        turnstile* device = it.value();
        if (device) {
            QString ip = device->deviceIP();
            QString deviceCode = device->deviceCode();
            QString deviceName = device->deviceName();
            
            qDebug() << "开启喇叭按钮被点击，影响设备ip: " << ip 
                     << "，设备编号: " << deviceCode 
                     << "，设备名: " << deviceName;
            
            ControlLog::writeLog("[admin]", "开启喇叭按钮被点击，影响设备编号: " + deviceCode + "，设备名: " + deviceName + "，设备ip: " + ip, 1);
        }
    }
}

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
    
    // 为每个选中的设备单独输出一条日志
    for (auto it = selectedDevices.constBegin(); it != selectedDevices.constEnd(); ++it) {
        const QString &deviceKey = it.key();
        turnstile* device = it.value();
        if (device) {
            QString ip = device->deviceIP();
            QString deviceCode = device->deviceCode();
            QString deviceName = device->deviceName();
            
            qDebug() << "关闭喇叭按钮被点击，影响设备ip: " << ip 
                     << "，设备编号: " << deviceCode 
                     << "，设备名: " << deviceName;
            
            ControlLog::writeLog("[admin]", "关闭喇叭按钮被点击，影响设备编号: " + deviceCode + "，设备名: " + deviceName + "，设备ip: " + ip, 1);
        }
    }
}

void HornControl::onStartIntercomClicked()
{
    if (!m_parentIndex) {
        qDebug() << "语音对讲按钮被点击，但父窗口指针为空";
        ControlLog::writeLog("[admin]", "语音对讲按钮被点击，但父窗口指针为空", 1);
        return;
    }
    
    // 获取选中设备
    const QMap<QString, turnstile*>& selectedDevices = m_parentIndex->getSelectedDevices();
    if (selectedDevices.isEmpty()) {
        qDebug() << "语音对讲按钮被点击，但没有选中任何设备";
        ControlLog::writeLog("[admin]", "语音对讲按钮被点击，但没有选中任何设备", 1);
        return;
    }
    
    // 为每个选中的设备单独输出一条日志
    for (auto it = selectedDevices.constBegin(); it != selectedDevices.constEnd(); ++it) {
        const QString &deviceKey = it.key();
        turnstile* device = it.value();
        if (device) {
            QString ip = device->deviceIP();
            QString deviceCode = device->deviceCode();
            QString deviceName = device->deviceName();
            
            qDebug() << "语音对讲按钮被点击，影响设备ip: " << ip 
                     << "，设备编号: " << deviceCode 
                     << "，设备名: " << deviceName;
            
            ControlLog::writeLog("[admin]", "语音对讲按钮被点击，影响设备编号: " + deviceCode + "，设备名: " + deviceName + "，设备ip: " + ip, 1);
        }
    }
}

void HornControl::onStopIntercomClicked()
{
    if (!m_parentIndex) {
        qDebug() << "关闭对讲按钮被点击，但父窗口指针为空";
        ControlLog::writeLog("[admin]", "关闭对讲按钮被点击，但父窗口指针为空", 1);
        return;
    }
    
    // 获取选中设备
    const QMap<QString, turnstile*>& selectedDevices = m_parentIndex->getSelectedDevices();
    if (selectedDevices.isEmpty()) {
        qDebug() << "关闭对讲按钮被点击，但没有选中任何设备";
        ControlLog::writeLog("[admin]", "关闭对讲按钮被点击，但没有选中任何设备", 1);
        return;
    }
    
    // 为每个选中的设备单独输出一条日志
    for (auto it = selectedDevices.constBegin(); it != selectedDevices.constEnd(); ++it) {
        const QString &deviceKey = it.key();
        turnstile* device = it.value();
        if (device) {
            QString ip = device->deviceIP();
            QString deviceCode = device->deviceCode();
            QString deviceName = device->deviceName();
            
            qDebug() << "关闭对讲按钮被点击，影响设备ip: " << ip 
                     << "，设备编号: " << deviceCode 
                     << "，设备名: " << deviceName;
            
            ControlLog::writeLog("[admin]", "关闭对讲按钮被点击，影响设备编号: " + deviceCode + "，设备名: " + deviceName + "，设备ip: " + ip, 1);
        }
    }
}

void HornControl::onLoopPlayClicked()
{
    if (!m_parentIndex) {
        qDebug() << "循环播放按钮被点击，但父窗口指针为空";
        ControlLog::writeLog("[admin]", "循环播放按钮被点击，但父窗口指针为空", 1);
        return;
    }
    
    // 获取选中设备
    const QMap<QString, turnstile*>& selectedDevices = m_parentIndex->getSelectedDevices();
    if (selectedDevices.isEmpty()) {
        qDebug() << "循环播放按钮被点击，但没有选中任何设备";
        ControlLog::writeLog("[admin]", "循环播放按钮被点击，但没有选中任何设备", 1);
        return;
    }
    
    QString text = m_textInput ? m_textInput->text() : "";
    
    // 为每个选中的设备单独输出一条日志
    for (auto it = selectedDevices.constBegin(); it != selectedDevices.constEnd(); ++it) {
        const QString &deviceKey = it.key();
        turnstile* device = it.value();
        if (device) {
            QString ip = device->deviceIP();
            QString deviceCode = device->deviceCode();
            QString deviceName = device->deviceName();
            
            qDebug() << "循环播放按钮被点击，影响设备ip: " << ip 
                     << "，设备编号: " << deviceCode 
                     << "，设备名: " << deviceName
                     << "，播放内容: " << text;
            
            ControlLog::writeLog("[admin]", "循环播放按钮被点击，影响设备编号: " + deviceCode + "，设备名: " + deviceName + "，设备ip: " + ip + "，播放内容: " + text, 1);
        }
    }
}

void HornControl::onStopLoopClicked()
{
    if (!m_parentIndex) {
        qDebug() << "停止循环按钮被点击，但父窗口指针为空";
        ControlLog::writeLog("[admin]", "停止循环按钮被点击，但父窗口指针为空", 1);
        return;
    }
    
    // 获取选中设备
    const QMap<QString, turnstile*>& selectedDevices = m_parentIndex->getSelectedDevices();
    if (selectedDevices.isEmpty()) {
        qDebug() << "停止循环按钮被点击，但没有选中任何设备";
        ControlLog::writeLog("[admin]", "停止循环按钮被点击，但没有选中任何设备", 1);
        return;
    }
    
    // 为每个选中的设备单独输出一条日志
    for (auto it = selectedDevices.constBegin(); it != selectedDevices.constEnd(); ++it) {
        const QString &deviceKey = it.key();
        turnstile* device = it.value();
        if (device) {
            QString ip = device->deviceIP();
            QString deviceCode = device->deviceCode();
            QString deviceName = device->deviceName();
            
            qDebug() << "停止循环按钮被点击，影响设备ip: " << ip 
                     << "，设备编号: " << deviceCode 
                     << "，设备名: " << deviceName;
            
            ControlLog::writeLog("[admin]", "停止循环按钮被点击，影响设备编号: " + deviceCode + "，设备名: " + deviceName + "，设备ip: " + ip, 1);
        }
    }
}

void HornControl::onBackClicked()
{
    qDebug() << "返回按钮被点击，关闭悬浮窗口";
    ControlLog::writeLog("[admin]", "返回按钮被点击，关闭悬浮窗口", 1);
    closeFloatingWindow();
}