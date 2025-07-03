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
    void setWeatherInfo(const QString &weather, const QString &temp, const QString &humidity, const QString &wind);
    void setWeatherIcon(const QString &iconPath);
    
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
    
    // 天气数据成员
    QString m_weather;
    QString m_temperature;
    QString m_humidity;
    QString m_wind;

    // UI元素
    QLabel *m_weatherIcon;
    QLabel *m_weatherInfo;
    QLabel *m_temperatureInfo;
    QLabel *m_humidityInfo;
    QLabel *m_windInfo;
};

#endif // WEATHER_H
