#ifndef WEATHER_H
#define WEATHER_H

#include <QObject>
#include <QLabel>
#include <QPixmap>

class Weather : public QObject
{
    Q_OBJECT

public:
    explicit Weather(QWidget *parent = nullptr);
    void setWeatherInfo(const QString &weather, const QString &temp, const QString &humidity,
                         const QString &wind, const QString &windDirection, const QString &visibility,
                         const QString &rainfall, const QString &gateStatus, const QString &lightStatus);
    void setDeviceInfo(const QString &name, const QString &code, const QString &location, 
                     const QString &address, const QString &video, const QString &remark, const QString &time);
    void setWeatherIcon(const QString &iconPath);
    void adjustListWidgetSize();
    
    // Getter方法
    QString currentWeather() const { return m_weather; }
    QString temperature() const { return m_temperature; }
    QString humidity() const { return m_humidity; }
    QString wind() const { return m_wind; }

    // UI元素访问
    QLabel* weatherIconLabel() { return m_weatherIcon; }
    QLabel* weatherInfoLabel() { return m_weatherInfo; }
    QLabel* temperatureLabel() { return m_temperatureInfo; }
    QLabel* humidityLabel() { return m_humidityInfo; }
    QLabel* windLabel() { return m_windInfo; }

private:
    void createWeatherWidget(QWidget *parent);
    
    // 设备信息成员
    QLabel *m_deviceName;     // 设备名称
    QLabel *m_deviceCode;     // 设备编码
    QLabel *m_deviceLocation; // 设备位置
    QLabel *m_deviceAddress;  // 设备地址
    QLabel *m_videoAddress;   // 视频流地址
    QLabel *m_deviceRemark;   // 设备备注
    QLabel *m_creationTime;   // 创建时间
    
    // 天气数据成员
    QString m_weather;       // 天气
    QString m_temperature;   // 温度
    QString m_humidity;      // 湿度
    QString m_wind;          // 风速
    QString m_windDirection; // 风向
    QString m_visibility;    // 能见度
    QString m_rainfall;      // 降雨量
    QString m_gateStatus;    // 闸门状态
    QString m_lightStatus;   // 灯光状态

    // UI元素
    QLabel *m_weatherIcon;       // 天气图标
    QLabel *m_weatherInfo;       // 天气描述
    QLabel *m_temperatureInfo;   // 温度信息
    QLabel *m_humidityInfo;      // 湿度信息
    QLabel *m_windInfo;          // 风速信息
    QLabel *m_windDirectionInfo; // 风向信息
    QLabel *m_visibilityInfo;    // 能见度信息
    QLabel *m_rainfallInfo;      // 降雨量信息
    QLabel *m_gateStatusInfo;    // 闸门状态信息
    QLabel *m_lightStatusInfo;   // 灯光状态信息
};

#endif // WEATHER_H
