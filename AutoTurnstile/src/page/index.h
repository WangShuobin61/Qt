#ifndef INDEX_H
#define INDEX_H

#include "basewindow.h"
#include "weather.h"
#include "turnstile.h"
#include "loopthread.h"
#include "floatingwindows.h"
#include "networker.h"
#include <QCoreApplication>
#include <QProcess>
#include <QApplication>
#include <QPushButton>
#include <QLabel>
#include <QPointer>
#include <QGridLayout>
#include <QFrame>
#include <QtCharts>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QScreen>
#include <QTimer>
#include <QVBoxLayout>
#include <QtCharts>
#include <QDateTime>
#include <qobject.h>
#include <QWidget>
#include <QTextEdit>

class Index : public BaseWindow
{
    Q_OBJECT
private:
    void setupUI();
    QLabel *titleLabel;
    QVBoxLayout *leftLayout; // 添加布局成员变量
    QPushButton *managerButton;
    QPushButton *exitButton;
    QPushButton *refreshVideoBtn; // 刷新视频按钮
    QLineEdit *videoInputEdit;   // 视频输入框
    QVBoxLayout *listLayout;     // 设备列表布局
    QGroupBox *deviceControlContainer; // 设备控制容器
    // 天气模块
    Weather *weather; // 天气组件成员变量
    networker *m_networker = nullptr; // 网络通信对象
    // 设备信息成员
    QPointer<QLabel> m_deviceName;     // 设备名称
    QPointer<QLabel> m_deviceCode;     // 设备编码
    QPointer<QLabel> m_videoAddress;   // 视频地址
    QPointer<QLabel> m_deviceRemark;   // 设备备注
    QPointer<QLabel> m_creationTime;   // 创建时间
    QPointer<QLabel> m_enterCar;       // 进入车辆数
    QPointer<QLabel> m_deviceLocation; // 设备位置
    QPointer<QLabel> m_deviceAddress;  // 设备地址
    // 饼图组件
    QChart *m_pieChart;
    QChartView *m_pieChartView;
    LoopThread *readLogThread;
    QTextEdit *controlLogTextEdit;
    FloatingWindows *m_floatingWindows; // 悬浮窗口管理类
    QWidget *rightContainer1; // 右侧主视频容器
    // 8个视频副窗容器
    QWidget *videoCon1;
    QWidget *videoCon2;
    QWidget *videoCon3;
    QWidget *videoCon4;
    QWidget *videoCon5;
    QWidget *videoCon6;
    QWidget *videoCon7;
    QWidget *videoCon8;

    friend class FloatingWindows; // 允许FloatingWindows访问Index的私有成员

    // 饼图相关成员函数
    QPieSeries* createClosureReleaseSeries();
    QPieSeries* createFaultAccidentSeries();
    struct DeviceInfo {
        QString deviceName;     // 设备名称
        QString deviceCode;     // 设备编码
        QString position;       // 设备位置
        QString deviceAddress;  // 设备地址
        QString videoAddress;   // 视频流地址
        QString remark;         // 设备备注
        QString creationTime;   // 创建时间
        QString temperature;    // 温度
        QString humidity;       // 湿度
        QString windSpeed;      // 风速
        QString windDirection;  // 风向
        QString visibility;     // 能见度
        QString rainfall;       // 降雨量
        QString gateStatus;     // 闸机状态
        QString lightStatus;    // 灯状态
        QString speakerStatus;  // 喇叭状态
        QString enterCar;       // 进入车辆数
    };
    DeviceInfo getDeviceInfoByID(const QString& deviceID); // 根据设备ID获取设备信息
    QVector<QCheckBox*> deviceCheckboxes;  // 存储所有设备复选框
    QMap<QString, turnstile*> selectedDevices; // 存储选中的设备
    QMap<QString, turnstile*> devices; // 存储所有设备
    QString lastSelectedDeviceID; // 最近选中的设备ID
    DeviceInfo initialDeviceInfo; // 初始设备信息缓存

public:
    explicit Index(QWidget *parent = nullptr);
    ~Index() override;
    void setDeviceInfo(const QString &name, const QString &code, const QString &videoAddress, const QString &remark, const QString &time);
    void updateEnterCarCount(const QString &enterCar);
    void updatePieChart(int close, int open);
    void setEnterCar(const QString &enterCar);
    const QMap<QString, turnstile*>& getSelectedDevices() const { return selectedDevices; }

private slots:
    void onManagerButtonClicked();
    void onExitButtonClicked();
    void onSelectAllClicked();
    void onInvertSelectionClicked();
    void onDeselectAllClicked();
    void onOpenRampClicked();
    void onCloseRampClicked();
    void onOpenAllClicked();
    void onOpenLightClicked();
    void onCloseLightClicked();
    void onStartCallClicked();
    void onDeviceCheckboxChanged(int state);       // 设备复选框状态改变槽函数
    void onLogUpdated(const QStringList &logLines);// 控制日志更新槽函数
    void onRefreshVideoClicked();                  // 刷新视频按钮点击槽函数
    
private:
    // 刷新设备列表显示的函数
    void refreshDeviceList();

};

#endif // INDEX_H
