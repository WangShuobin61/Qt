#ifndef TURNSTILE_H
#define TURNSTILE_H

#include <QString>
#include <QDateTime>
#include <QDebug>
#include <QApplication>

class QApplication;
class Map;  // 添加前置声明

class turnstile
{
public:
    // 构造函数
    turnstile();

    // 设备信息访问方法
    // 设备名称
    QString deviceName() const;
    void setDeviceName(const QString &name);

    // 地理位置
    double y() const;
    double x() const;
    void setGeoLocation(double y, double x);

    // 网络配置
    QString deviceIP() const;
    quint16 devicePort() const;
    void setNetworkConfig(const QString &ip, quint16 port);

    // 视频配置
    QString videoIP() const;
    quint16 videoPort() const;
    void setVideoConfig(const QString &ip, quint16 port);

    // 设备备注
    QString remark() const;
    void setRemark(const QString &remark);

    // 设备编码方法
    QString deviceCode() const;
    void setDeviceCode(const QString &code);

    // 创建时间方法
    QDateTime creationTime() const;
    void setCreationTime(const QDateTime &time);

    // 状态判断方法
    bool isClosed() const;

    // 数据库操作
    static QMap<QString, turnstile*> loadFromDatabase();
    static void deleteAllInstances();

    // 天气信息访问方法
    QString weather() const;
    void setWeather(const QString &weather);

    // 温度信息访问方法
    QString temperature() const;
    void setTemperature(double temperature);

    // 湿度信息访问方法
    QString humidity() const;
    void setHumidity(double humidity);

    // 风速信息访问方法
    QString windSpeed() const;
    void setWindSpeed(double windSpeed);

    // 风向信息访问方法
    QString windDirection() const;
    void setWindDirection(const QString &windDirection);

    // 能见度信息访问方法
    QString visibility() const;
    void setVisibility(int visibility);

    // 降雨量信息访问方法
    QString rainfall() const;
    void setRainfall(double rainfall);

    // 门状态信息访问方法
    QString gateStatus() const;
    void setGateStatus(const QString &gateStatus);

    // 灯状态信息访问方法
    QString lightStatus() const;
    void setLightStatus(const QString &lightStatus);

    // 喇叭状态信息访问方法
    QString speakerStatus() const;
    void setSpeakerStatus(const QString &speakerStatus);

    // 进入车流量信息访问方法
    QString enterCar() const;
    void setEnterCar(int enterCar);

    // 离开车流量信息访问方法
    QString leaveCar() const;
    void setLeaveCar(int leaveCar);

    // 日志时间信息访问方法
    QString logTime() const;
    void setLogTime(const QDateTime &logTime);

signals:
    void markerRequested(const turnstile& ts);  // 新增信号

private:
    // 成员变量
    QString deviceName_;   // 设备名称
    int x_;               // x坐标
    int y_;               // y坐标
    QString deviceIP_;      // 设备通信IP
    quint16 devicePort_;    // 设备通信端口
    QString videoIP_;       // 视频流IP
    quint16 videoPort_;     // 视频流端口
    QString remark_;        // 附加备注
    QString deviceCode_;     // 设备唯一编码
    QDateTime creationTime_; // 设备创建时间
    QString weather_;        // 天气信息
    double temperature_;    // 温度信息
    double humidity_;       // 湿度信息
    double windSpeed_;      // 风速信息
    QString windDirection_;  // 风向信息
    int visibility_;     // 能见度信息
    double rainfall_;       // 降雨量信息
    QString gateStatus_;     // 门状态信息
    QString lightStatus_;    // 灯状态信息
    QString speakerStatus_;    // 喇叭状态信息
    int enterCar_;       // 进入车流量信息
    int leaveCar_;       // 离开车流量信息
    QDateTime logTime_;      // 日志时间信息
    
    // 实例容器
    static QMap<QString, turnstile*> instances_;
};

#endif // TURNSTILE_H
