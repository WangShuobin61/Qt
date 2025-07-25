#ifndef WEATHER_H
#define WEATHER_H

#include <QWidget>
#include <QLabel>
#include <QPixmap>

class Weather : public QWidget
{
    Q_OBJECT

public:
    explicit Weather(QWidget *parent = nullptr);
    ~Weather() override;
    void setWeatherInfo( const QString &temp, const QString &humidity,
                         const QString &wind, const QString &windDirection, const QString &visibility,
                         const QString &rainfall, const QString &gateStatus, const QString &lightStatus);
    void setWeatherIcon(const QString &iconPath);
    void adjustListWidgetSize();
    
    // Getter方法
    //QString currentWeather() const { return m_weather; }
    QString temperature() const { return m_temperature; }
    QString humidity() const { return m_humidity; }
    QString wind() const { return m_wind; }
    QString windDirection() const { return m_windDirection; }
    QString visibility() const { return m_visibility; }
    QString rainfall() const { return m_rainfall; }
    QString gateStatus() const { return m_gateStatus; }
    QString lightStatus() const { return m_lightStatus; }

    // UI元素访问
    //QLabel* weatherIconLabel() { return m_weatherIcon; }

    //QLabel* weatherInfoLabel() { return m_weatherInfo; }
    QLabel* temperatureLabel() { return m_temperatureInfo; }
    QLabel* humidityLabel() { return m_humidityInfo; }
    QLabel* windLabel() { return m_windInfo; }
    QLabel* windDirectionLabel() { return m_windDirectionInfo; }
    QLabel* visibilityLabel() { return m_visibilityInfo; }
    QLabel* rainfallLabel() { return m_rainfallInfo; }
    QLabel* gateStatusLabel() { return m_gateStatusInfo; }
    QLabel* lightStatusLabel() { return m_lightStatusInfo; }

private:
    void createWeatherWidget();
    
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
