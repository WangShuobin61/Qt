#include "weather.h"
#include <QVBoxLayout>
#include <QFrame>

Weather::Weather(QWidget *parent)
{
    createWeatherWidget(parent);
}

void Weather::createWeatherWidget(QWidget *parent)
{
    QWidget *weatherWidget = new QWidget(parent);
    weatherWidget->setStyleSheet("border: 1px solid #2c3c76;");
    QVBoxLayout *weatherLayout = new QVBoxLayout(weatherWidget);
    
    // 标题
    QLabel *titleLabel = new QLabel("天气信息", weatherWidget);
    titleLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold; border: 1px solid #0f214f; text-align: center;");
    titleLabel->setFixedHeight(30);
    
    // 内容布局
    QHBoxLayout *contentLayout = new QHBoxLayout();
    
    // 天气图标
    m_weatherIcon = new QLabel(weatherWidget);
    m_weatherIcon->setFixedSize(60, 60);
    m_weatherIcon->setStyleSheet("border: 1px solid #0f214f; padding: 2px;");
    
    // 信息标签
    QString infoStyle = "color: white; font-size: 12px; border: 1px solid #0f214f;";
    //padding: 2px; margin: 2px;
    
    m_weatherInfo = new QLabel("--", weatherWidget);
    m_temperatureInfo = new QLabel("--", weatherWidget);
    m_humidityInfo = new QLabel("--", weatherWidget);
    m_windInfo = new QLabel("--", weatherWidget);
    
    QVBoxLayout *infoLayout = new QVBoxLayout();
    infoLayout->addWidget(m_weatherInfo);
    infoLayout->addWidget(m_temperatureInfo);
    infoLayout->addWidget(m_humidityInfo);
    infoLayout->addWidget(m_windInfo);

    //infoStyle = "color: white; font-size: 12px; border: 1px solid #0f214f; padding: 2px; margin: 2px;";
    m_weatherInfo->setStyleSheet(infoStyle);
    m_temperatureInfo->setStyleSheet(infoStyle);
    m_humidityInfo->setStyleSheet(infoStyle);
    m_windInfo->setStyleSheet(infoStyle);
    
    contentLayout->addWidget(m_weatherIcon);
    contentLayout->addLayout(infoLayout);
    
    weatherLayout->addWidget(titleLabel);
    weatherLayout->addLayout(contentLayout);
}

void Weather::setWeatherInfo(const QString &weather, const QString &temp, const QString &humidity, const QString &wind)
{
    m_weather = weather;
    m_temperature = temp;
    m_humidity = humidity;
    m_wind = wind;
    
    m_weatherInfo->setText("天气: " + weather);
    m_temperatureInfo->setText("温度: " + temp);
    m_humidityInfo->setText("湿度: " + humidity);
    m_windInfo->setText("风力: " + wind);
}

void Weather::setWeatherIcon(const QString &iconPath)
{
    QPixmap pixmap(iconPath);
    if (!pixmap.isNull()) {
        m_weatherIcon->setPixmap(pixmap.scaled(m_weatherIcon->size(), Qt::KeepAspectRatio));
    }
}
