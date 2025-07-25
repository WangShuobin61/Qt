#include "weather.h"
#include <QVBoxLayout>
#include <QFrame>
#include <QScrollArea> 
#include <QTimer> 
#include <QGroupBox>

Weather::Weather(QWidget *parent) : QWidget(parent)
{
    createWeatherWidget();
}

void Weather::createWeatherWidget()
{
    // 设置自身作为容器部件
    setStyleSheet("border: 1px solid #fffdd7;");//  #2c3c76  #fffdd7
    QVBoxLayout *weatherLayout = new QVBoxLayout(this);
    weatherLayout->setContentsMargins(0, 0, 0, 0);
    // 由布局管理器根据拉伸因子自动分配空间
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // 创建列表容器和布局（使用QGroupBox替代QWidget）
    QGroupBox *listWidget = new QGroupBox("传感器信息");
    QVBoxLayout *listLayout = new QVBoxLayout(listWidget);
    // 设置QGroupBox样式
    listWidget->setStyleSheet(
        "QGroupBox { border: 1px solid #2c3c76; border-radius: 3px; margin-top: 10px; color: white; font-size: 14px; font-weight: bold; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 3px 0 3px; }");

    listLayout->setAlignment(Qt::AlignTop);
    listLayout->setSpacing(5);

    listWidget->setContentsMargins(0, 0, 0, 0); 
    weatherLayout->addWidget(listWidget);

    // 传感器信息标签
    QString infoStyle = "color: white; font-size: 12px; border: 1px solid #0f214f;";

    m_temperatureInfo = new QLabel("--");
    m_humidityInfo = new QLabel("--");
    m_windInfo = new QLabel("--");
    m_windDirectionInfo = new QLabel("--");
    m_visibilityInfo = new QLabel("--");
    m_rainfallInfo = new QLabel("--");
    m_gateStatusInfo = new QLabel("--");
    m_lightStatusInfo = new QLabel("--");

    // 应用传感器信息样式
    QVector<QLabel*> sensorLabels = {m_temperatureInfo, m_humidityInfo, 
                                   m_windInfo, m_windDirectionInfo, m_visibilityInfo, 
                                   m_rainfallInfo, m_gateStatusInfo, m_lightStatusInfo};
    for(QLabel* label : sensorLabels) {
        label->setStyleSheet(infoStyle);
        label->setMinimumHeight(20); // 设置最小高度防止重叠
        label->setMinimumWidth(150); // 设置最小宽度确保两列布局美观
    }

    // 传感器信息网格布局 (4行2列)
    QGridLayout *sensorInfoLayout = new QGridLayout();
    sensorInfoLayout->setSpacing(5);
    sensorInfoLayout->setContentsMargins(2, 2, 2, 2);
    // 添加传感器标签到网格布局
    sensorInfoLayout->addWidget(m_temperatureInfo, 0, 0);    // 温度 - 第1行第1列
    sensorInfoLayout->addWidget(m_humidityInfo, 0, 1);       // 湿度 - 第1行第2列
    sensorInfoLayout->addWidget(m_windInfo, 1, 0);          // 风速 - 第2行第1列
    sensorInfoLayout->addWidget(m_windDirectionInfo, 1, 1); // 风向 - 第2行第2列
    sensorInfoLayout->addWidget(m_visibilityInfo, 2, 0);    // 能见度 - 第3行第1列
    sensorInfoLayout->addWidget(m_rainfallInfo, 2, 1);      // 降雨量 - 第3行第2列
    sensorInfoLayout->addWidget(m_gateStatusInfo, 3, 0);    // 闸门状态 - 第4行第1列
    sensorInfoLayout->addWidget(m_lightStatusInfo, 3, 1);   // 灯光状态 - 第4行第2列

    listLayout->addLayout(sensorInfoLayout);

    // 添加底部拉伸空间
    //listLayout->addStretch();
}

Weather::~Weather()
{
    // 析构函数实现（如果需要清理资源）
}

void Weather::setWeatherInfo(const QString &temp, const QString &humidity,
                                  const QString &wind, const QString &windDirection, const QString &visibility,
                                  const QString &rainfall, const QString &gateStatus, const QString &lightStatus)
{
    //m_weather = weather;
    m_temperature = temp;
    m_humidity = humidity;
    m_wind = wind;
    m_windDirection = windDirection;
    m_visibility = visibility;
    m_rainfall = rainfall;
    m_gateStatus = gateStatus;
    m_lightStatus = lightStatus;
    
    //m_weatherInfo->setText("天气：" + weather);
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
