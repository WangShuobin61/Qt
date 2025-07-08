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
    double latitude() const;
    double longitude() const;
    void setGeoLocation(double lat, double lng);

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

    // 数据库操作
    static QMap<QString, turnstile*> loadFromDatabase();
    static void deleteAllInstances();
    
signals:
    void markerRequested(const turnstile& ts);  // 新增信号

private:
    // 成员变量
    QString deviceName_;   // 设备名称
    int latitude_;       // y坐标
    int longitude_;      // x坐标
    QString deviceIP_;      // 设备通信IP
    quint16 devicePort_;    // 设备通信端口
    QString videoIP_;       // 视频流IP
    quint16 videoPort_;     // 视频流端口
    QString remark_;        // 附加备注
    QString deviceCode_;     // 设备唯一编码
    QDateTime creationTime_; // 设备创建时间
    
    // 实例容器
    static QMap<QString, turnstile*> instances_;
};

#endif // TURNSTILE_H
