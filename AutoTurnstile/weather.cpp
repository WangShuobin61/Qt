#include "weather.h"
#include <QVBoxLayout>
#include <QFrame>
#include <QScrollArea> 
#include <QTimer> 

Weather::Weather(QWidget *parent)
{
    createWeatherWidget(parent);
}

void Weather::createWeatherWidget(QWidget *parent)
{
    QWidget *weatherWidget = new QWidget(parent);
    // 设置高度为父容器的50%
    if (parent) {
        weatherWidget->setFixedHeight(parent->height() * 0.5);
        weatherWidget->setFixedWidth(parent->width());
        QObject::connect(parent, static_cast<void (QWidget::*)(const QSize&)>(&QWidget::resize), weatherWidget, [weatherWidget, parent]() {
            weatherWidget->setFixedHeight(parent->height() * 0.5);
            weatherWidget->setFixedWidth(parent->width());
        });
    }
    weatherWidget->setStyleSheet("border: 1px solid #fffdd7;");//  #2c3c76  #fffdd7
    QVBoxLayout *weatherLayout = new QVBoxLayout(weatherWidget);

    // 创建滚动区域
    QScrollArea *scrollArea = new QScrollArea(weatherWidget);
    scrollArea->setWidgetResizable(false);
    scrollArea->setStyleSheet("border: 1px solid #e00724;");
    // scrollArea->setStyleSheet(
    //     "QScrollArea { border: 1px solid #e00724; }"
    //     "QScrollArea > QWidget > QWidget { border: none; }" // 移除内部组件边框
    // );
    weatherLayout->addWidget(scrollArea, 1);

    // 创建列表容器和布局
    QWidget *listWidget = new QWidget();
    QVBoxLayout *listLayout = new QVBoxLayout(listWidget);
    //边框颜色
    listWidget->setStyleSheet("border: 1px solid #2c3c76;");//   #2c3c76   #fffdd8

    listLayout->setAlignment(Qt::AlignTop);//垂直居中
    listLayout->setSpacing(5);
    listWidget->setContentsMargins(5, 5, 5, 5);
    scrollArea->setWidget(listWidget);

    QObject::connect(scrollArea->viewport(), static_cast<void (QWidget::*)(const QSize&)>(&QWidget::resize), [listWidget, scrollArea]() {
        listWidget->setFixedWidth(scrollArea->viewport()->width());
    });


    // 传感器信息标题
    QLabel *titleLabel = new QLabel("传感器信息");
    titleLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold; border: 1px solid #0f214f; text-align: center;");
    titleLabel->setFixedHeight(30);
    listLayout->addWidget(titleLabel);

    // 传感器内容布局
    QHBoxLayout *contentLayout = new QHBoxLayout();

    // 天气图标
    m_weatherIcon = new QLabel();
    m_weatherIcon->setFixedSize(60, 60);
    m_weatherIcon->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_weatherIcon->setStyleSheet("border: 1px solid #0f214f; padding: 2px;");

    // 传感器信息标签
    QString infoStyle = "color: white; font-size: 12px; border: 1px solid #0f214f;";

    m_weatherInfo = new QLabel("--");
    m_temperatureInfo = new QLabel("--");
    m_humidityInfo = new QLabel("--");
    m_windInfo = new QLabel("--");
    m_windDirectionInfo = new QLabel("--");
    m_visibilityInfo = new QLabel("--");
    m_rainfallInfo = new QLabel("--");
    m_gateStatusInfo = new QLabel("--");
    m_lightStatusInfo = new QLabel("--");

    // 应用传感器信息样式
    QVector<QLabel*> sensorLabels = {m_weatherInfo, m_temperatureInfo, m_humidityInfo, 
                                   m_windInfo, m_windDirectionInfo, m_visibilityInfo, 
                                   m_rainfallInfo, m_gateStatusInfo, m_lightStatusInfo};
    for(QLabel* label : sensorLabels) {
        label->setStyleSheet(infoStyle);
        label->setMinimumHeight(20); // 设置最小高度防止重叠
    }

    // 传感器信息垂直布局
    QVBoxLayout *sensorInfoLayout = new QVBoxLayout();
    sensorInfoLayout->setSpacing(5);
    sensorInfoLayout->setContentsMargins(2, 2, 2, 2);
    sensorInfoLayout->addWidget(m_weatherInfo);        // 天气
    sensorInfoLayout->addWidget(m_temperatureInfo);    // 温度
    sensorInfoLayout->addWidget(m_humidityInfo);       // 湿度
    sensorInfoLayout->addWidget(m_windInfo);          // 风速
    sensorInfoLayout->addWidget(m_windDirectionInfo); // 风向
    sensorInfoLayout->addWidget(m_visibilityInfo);    // 能见度
    sensorInfoLayout->addWidget(m_rainfallInfo);      // 降雨量
    sensorInfoLayout->addWidget(m_gateStatusInfo);    // 闸门状态
    sensorInfoLayout->addWidget(m_lightStatusInfo);   // 灯光状态
    //sensorInfoLayout->addStretch();

    // 添加到水平布局
    contentLayout->addWidget(m_weatherIcon);
    contentLayout->addLayout(sensorInfoLayout);
    listLayout->addLayout(contentLayout);

    // 添加底部拉伸空间
    //listLayout->addStretch();
}

void Weather::setWeatherInfo(const QString &weather, const QString &temp, const QString &humidity,
                                  const QString &wind, const QString &windDirection, const QString &visibility,
                                  const QString &rainfall, const QString &gateStatus, const QString &lightStatus)
{
    m_weather = weather;
    m_temperature = temp;
    m_humidity = humidity;
    m_wind = wind;
    m_windDirection = windDirection;
    m_visibility = visibility;
    m_rainfall = rainfall;
    m_gateStatus = gateStatus;
    m_lightStatus = lightStatus;
    
    m_weatherInfo->setText("天气：" + weather);
    m_temperatureInfo->setText("温度：" + temp);
    m_humidityInfo->setText("湿度：" + humidity);
    m_windInfo->setText("风速：" + wind);
    m_windDirectionInfo->setText("风向：" + windDirection);
    m_visibilityInfo->setText("能见度：" + visibility + " 米");
    m_rainfallInfo->setText("降雨量：" + rainfall + " mm");
    m_gateStatusInfo->setText("闸门状态：" + gateStatus);
    m_lightStatusInfo->setText("灯光状态：" + lightStatus);

}


void Weather::setWeatherIcon(const QString &iconPath)
{
    QPixmap pixmap(iconPath);
    if (!pixmap.isNull()) {
        m_weatherIcon->setPixmap(pixmap.scaled(m_weatherIcon->size(), Qt::KeepAspectRatio));
    }
}
