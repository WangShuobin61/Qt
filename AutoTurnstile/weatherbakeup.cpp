#include "weather.h"
#include <QVBoxLayout>
#include <QFrame>
#include <QScrollArea> 

Weather::Weatherbakeup(QWidget *parent)
{
    createWeatherWidget(parent);
}

void Weather::createWeatherWidget(QWidget *parent)
{
    QWidget *weatherWidget = new QWidget(parent);
    weatherWidget->setStyleSheet("border: 1px solid #fffdd7;");//rgb(24, 59, 187)  #fffdd7
    QVBoxLayout *weatherLayout = new QVBoxLayout(weatherWidget);

    // 滚动区域
    QScrollArea *weatherScrollArea = new QScrollArea(weatherWidget);
    weatherScrollArea->setWidgetResizable(true);
    weatherScrollArea->setStyleSheet("border: 1px solid #ee1111;");//  #2c3c76  #fffdd7
    weatherLayout->addWidget(weatherScrollArea);//滚动区域添加到天气垂直布局

    // 创建主容器和布局
    QWidget *listWidget = new QWidget();
    QVBoxLayout *listLayout = new QVBoxLayout(listWidget);
    listLayout->setSpacing(5);
    listWidget->setContentsMargins(5, 5, 5, 5);
    weatherScrollArea->setWidget(listWidget);
    weatherLayout->addWidget(weatherScrollArea);

    // 设备基本信息标题
    QLabel *deviceTitleLabel = new QLabel("设备基本信息");
    deviceTitleLabel->setStyleSheet(
        "color: white; "
        "font-weight: bold; "
        "padding: 5px; "
        "border: 1px solid #e3fc00; "
    );
    listLayout->addWidget(deviceTitleLabel);

    // 设备信息内容
    QString deviceStyle = "color: white; font-size: 12px; border: 1px solid #0f214f;";

    m_deviceName = new QLabel("设备名称：--");
    m_deviceCode = new QLabel("设备编码：--");
    m_deviceLocation = new QLabel("设备位置：--");
    m_deviceAddress = new QLabel("设备地址：--");
    m_videoAddress = new QLabel("视频地址：--");
    m_deviceRemark = new QLabel("设备备注：--");
    m_creationTime = new QLabel("创建时间：--");

    // 添加设备信息到列表布局
    listLayout->addWidget(m_deviceName);
    listLayout->addWidget(m_deviceCode);
    listLayout->addWidget(m_deviceLocation);
    listLayout->addWidget(m_deviceAddress);
    listLayout->addWidget(m_videoAddress);
    listLayout->addWidget(m_deviceRemark);
    listLayout->addWidget(m_creationTime);

    // 分割线
    QFrame *divider = new QFrame();
    divider->setFrameShape(QFrame::HLine);
    divider->setStyleSheet("background-color: #2c3c76; margin:5px 0;");
    listLayout->addWidget(divider);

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
    // 移除重复的infoStyle声明，使用已有的deviceStyle
    m_weatherInfo = new QLabel("--");
    m_temperatureInfo = new QLabel("--");
    m_humidityInfo = new QLabel("--");
    m_windInfo = new QLabel("--");
    m_windDirectionInfo = new QLabel("--");
    m_visibilityInfo = new QLabel("--");
    m_rainfallInfo = new QLabel("--");
    m_gateStatusInfo = new QLabel("--");
    m_lightStatusInfo = new QLabel("--");

    // 应用传感器信息样式 - 使用已定义的deviceStyle
    m_weatherInfo->setStyleSheet(deviceStyle);
    m_temperatureInfo->setStyleSheet(deviceStyle);
    m_humidityInfo->setStyleSheet(deviceStyle);
    m_windInfo->setStyleSheet(deviceStyle);
    m_windDirectionInfo->setStyleSheet(deviceStyle);
    m_visibilityInfo->setStyleSheet(deviceStyle);
    m_rainfallInfo->setStyleSheet(deviceStyle);
    m_gateStatusInfo->setStyleSheet(deviceStyle);
    m_lightStatusInfo->setStyleSheet(deviceStyle);

    // 传感器信息垂直布局 - 移除重复的infoLayout声明
    QVBoxLayout *sensorInfoLayout = new QVBoxLayout();
    sensorInfoLayout->setSpacing(5);
    sensorInfoLayout->setContentsMargins(2, 2, 2, 2);
    sensorInfoLayout->addWidget(m_weatherInfo);
    sensorInfoLayout->addWidget(m_temperatureInfo);
    sensorInfoLayout->addWidget(m_humidityInfo);
    sensorInfoLayout->addWidget(m_windInfo);
    sensorInfoLayout->addWidget(m_windDirectionInfo);
    sensorInfoLayout->addWidget(m_visibilityInfo);
    sensorInfoLayout->addWidget(m_rainfallInfo);
    sensorInfoLayout->addWidget(m_gateStatusInfo);
    sensorInfoLayout->addWidget(m_lightStatusInfo);
    sensorInfoLayout->addStretch();

    // 添加到水平布局
    contentLayout->addWidget(m_weatherIcon);
    contentLayout->addLayout(sensorInfoLayout);
    listLayout->addLayout(contentLayout);

    // 添加底部拉伸空间
    listLayout->addStretch();
    //contentLayout->addStretch();  // 右侧添加弹性空间
    m_weatherIcon->setStyleSheet("border: 1px solid #0f214f; padding: 2px;");
    
    // 信息标签
    QString infoStyle = "color: white; font-size: 12px; border: 1px solid #0f214f;";
    //padding: 2px; margin: 2px;
    
    m_weatherInfo = new QLabel("--", weatherWidget);              // 天气描述
    m_temperatureInfo = new QLabel("--", weatherWidget);          // 温度信息
    m_humidityInfo = new QLabel("--", weatherWidget);             // 湿度信息
    m_windInfo = new QLabel("--", weatherWidget);                // 风速信息
    m_windDirectionInfo = new QLabel("--", weatherWidget);      // 风向信息
    m_visibilityInfo = new QLabel("--", weatherWidget);         // 能见度信息
    m_rainfallInfo = new QLabel("--", weatherWidget);          // 降雨量信息
    m_gateStatusInfo = new QLabel("--", weatherWidget);        // 闸门状态信息
    m_lightStatusInfo = new QLabel("--", weatherWidget);       // 灯光状态信息
    
    // // 应用传感器信息样式
    // QVector<QLabel*> newLabels = {m_windDirectionInfo, m_visibilityInfo, m_rainfallInfo, m_gateStatusInfo, m_lightStatusInfo};
    // for(QLabel* label : newLabels) {
    //     label->setStyleSheet(infoStyle);
    // }
    
    QVBoxLayout *infoLayout = new QVBoxLayout();
    infoLayout->setSpacing(5);  // 与设备信息布局保持一致
    infoLayout->setContentsMargins(2, 2, 2, 2);
    infoLayout->addWidget(m_weatherInfo);
    infoLayout->addWidget(m_temperatureInfo);
    infoLayout->addWidget(m_humidityInfo);
    infoLayout->addWidget(m_windInfo);
    infoLayout->addWidget(m_windDirectionInfo);
    infoLayout->addWidget(m_visibilityInfo);  
    infoLayout->addWidget(m_rainfallInfo); 
    infoLayout->addWidget(m_gateStatusInfo);
    infoLayout->addWidget(m_lightStatusInfo);
    infoLayout->addStretch();  // 添加弹性空间避免充满布局

    //infoStyle = "color: white; font-size: 12px; border: 1px solid #0f214f; padding: 2px; margin: 2px;";
    m_weatherInfo->setStyleSheet(infoStyle);
    m_temperatureInfo->setStyleSheet(infoStyle);
    m_humidityInfo->setStyleSheet(infoStyle);
    m_windInfo->setStyleSheet(infoStyle);
    m_windDirectionInfo->setStyleSheet(infoStyle);
    m_visibilityInfo->setStyleSheet(infoStyle);
    m_rainfallInfo->setStyleSheet(infoStyle);
    m_gateStatusInfo->setStyleSheet(infoStyle);
    m_lightStatusInfo->setStyleSheet(infoStyle);
    
    contentLayout->addWidget(m_weatherIcon);
    contentLayout->addLayout(infoLayout);
    
    weatherLayout->addWidget(titleLabel);
    weatherLayout->addLayout(contentLayout);
    weatherLayout->addStretch();  // 添加底部拉伸空间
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

    
    // 初始化新增标签样式
    // QVector<QLabel*> sensorLabels = {m_windDirectionInfo, m_visibilityInfo, m_rainfallInfo, m_gateStatusInfo, m_lightStatusInfo};
    // for(QLabel* label : sensorLabels) {
    //     label->setStyleSheet(infoStyle);
    // }
}

void Weather::setDeviceInfo(const QString &name, const QString &code, const QString &location,
                     const QString &address, const QString &video, const QString &remark, const QString &time)
{
    m_deviceName->setText("设备名称：" + name);
    m_deviceCode->setText("设备编码：" + code);
    m_deviceLocation->setText("设备位置：" + location);
    m_deviceAddress->setText("设备地址：" + address);
    m_videoAddress->setText("视频地址：" + video);
    m_deviceRemark->setText("设备备注：" + remark);
    m_creationTime->setText("创建时间：" + time);
}

void Weather::setWeatherIcon(const QString &iconPath)
{
    QPixmap pixmap(iconPath);
    if (!pixmap.isNull()) {
        m_weatherIcon->setPixmap(pixmap.scaled(m_weatherIcon->size(), Qt::KeepAspectRatio));
    }
}






#include "weather.h"
#include <QVBoxLayout>
#include <QFrame>
#include <QScrollArea> 

Weather::Weather(QWidget *parent)
{
    createWeatherWidget(parent);
}

void Weather::createWeatherWidget(QWidget *parent)
{
    QWidget *weatherWidget = new QWidget(parent);
    weatherWidget->setStyleSheet("border: 1px solid #fffdd7;");//  #2c3c76  #fffdd7
    QVBoxLayout *weatherLayout = new QVBoxLayout(weatherWidget);
    //滚动区域
    QScrollArea *weatherScrollArea = new QScrollArea(weatherWidget);
    weatherScrollArea->setWidgetResizable(true);
    weatherScrollArea->setStyleSheet("border: 1px solid #ee1111;");//  #2c3c76  #fffdd7
    weatherScrollArea->setContentsMargins(0,0,0,0);//设置滚动区域内容边距为0
    weatherLayout->addWidget(weatherScrollArea);//滚动区域添加到天气垂直布局
    // 设备基本信息标题
    QLabel *deviceTitleLabel = new QLabel("设备基本信息");.
    deviceTitleLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);//设备标题标签扩展到水平和垂直方向
    //deviceTitleLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold; border: 1px solid #0f214f; text-align: center;");
    deviceTitleLabel->setStyleSheet(
        "color: white; "
        "font-weight: bold; "
        "padding: 5px; "
        "border: 1px solid #32fc00; "
    );
    weatherScrollArea->setWidget(deviceTitleLabel);
    //deviceTitleLabel->setFixedHeight(30);

    // 设备信息内容
    QVBoxLayout *deviceInfoLayout = new QVBoxLayout(weatherScrollArea);
    QString deviceStyle = "color: white; font-size: 12px; border: 1px solid #0f214f;";

    m_deviceName = new QLabel("设备名称：--");
    m_deviceCode = new QLabel("设备编码：--");
    m_deviceLocation = new QLabel("设备位置：--");
    m_deviceAddress = new QLabel("设备地址：--");
    m_videoAddress = new QLabel("视频地址：--");
    m_deviceRemark = new QLabel("设备备注：--");
    m_creationTime = new QLabel("创建时间：--");

    // 应用样式
    // QVector<QLabel*> deviceLabels = {m_deviceName, m_deviceCode, m_deviceLocation, 
    //                               m_deviceAddress, m_videoAddress, m_deviceRemark, m_creationTime};
    // for(QLabel* label : deviceLabels) {
    //     label->setStyleSheet(deviceStyle);
    // }

    // 添加设备信息
    deviceInfoLayout->addWidget(deviceTitleLabel);
    deviceInfoLayout->addWidget(m_deviceName);
    deviceInfoLayout->addWidget(m_deviceCode);
    deviceInfoLayout->addWidget(m_deviceLocation);
    deviceInfoLayout->addWidget(m_deviceAddress);
    deviceInfoLayout->addWidget(m_videoAddress);
    deviceInfoLayout->addWidget(m_deviceRemark);
    deviceInfoLayout->addWidget(m_creationTime);

    // 分割线
    QFrame *divider = new QFrame(weatherWidget);
    divider->setFrameShape(QFrame::HLine);
    divider->setStyleSheet("background-color: #2c3c76; margin:5px 0;");

    // 将设备信息添加到主布局
    weatherScrollArea->setLayout(deviceInfoLayout);
    weatherLayout->addWidget(divider);

    
    // 标题
    QLabel *titleLabel = new QLabel("传感器信息");
    titleLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold; border: 1px solid #0f214f; text-align: center;");
    titleLabel->setFixedHeight(30);
    
    // 内容布局
    QHBoxLayout *contentLayout = new QHBoxLayout();
    
    // 天气图标
    m_weatherIcon = new QLabel(weatherScrollArea);
    m_weatherIcon->setFixedSize(60, 60);
    m_weatherIcon->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);  // 固定尺寸策略
    //contentLayout->addStretch();  // 右侧添加弹性空间
    m_weatherIcon->setStyleSheet("border: 1px solid #0f214f; padding: 2px;");
    
    // 信息标签
    QString infoStyle = "color: white; font-size: 12px; border: 1px solid #0f214f;";
    //padding: 2px; margin: 2px;
    
    m_weatherInfo = new QLabel("--", weatherScrollArea);              // 天气描述
    m_temperatureInfo = new QLabel("--", weatherScrollArea);          // 温度信息
    m_humidityInfo = new QLabel("--", weatherScrollArea);             // 湿度信息
    m_windInfo = new QLabel("--", weatherScrollArea);                // 风速信息
    m_windDirectionInfo = new QLabel("--", weatherScrollArea);      // 风向信息
    m_visibilityInfo = new QLabel("--", weatherScrollArea);         // 能见度信息
    m_rainfallInfo = new QLabel("--", weatherScrollArea);          // 降雨量信息
    m_gateStatusInfo = new QLabel("--", weatherScrollArea);        // 闸门状态信息
    m_lightStatusInfo = new QLabel("--", weatherScrollArea);       // 灯光状态信息
    
    // // 应用传感器信息样式
    // QVector<QLabel*> newLabels = {m_windDirectionInfo, m_visibilityInfo, m_rainfallInfo, m_gateStatusInfo, m_lightStatusInfo};
    // for(QLabel* label : newLabels) {
    //     label->setStyleSheet(infoStyle);
    // }
    
    QVBoxLayout *infoLayout = new QVBoxLayout();
    infoLayout->setSpacing(5);  // 与设备信息布局保持一致
    infoLayout->setContentsMargins(2, 2, 2, 2);
    infoLayout->addWidget(m_weatherInfo);
    infoLayout->addWidget(m_temperatureInfo);
    infoLayout->addWidget(m_humidityInfo);
    infoLayout->addWidget(m_windInfo);
    infoLayout->addWidget(m_windDirectionInfo);
    infoLayout->addWidget(m_visibilityInfo);  
    infoLayout->addWidget(m_rainfallInfo); 
    infoLayout->addWidget(m_gateStatusInfo);
    infoLayout->addWidget(m_lightStatusInfo);
    infoLayout->addStretch();  // 添加弹性空间避免充满布局

    //infoStyle = "color: white; font-size: 12px; border: 1px solid #0f214f; padding: 2px; margin: 2px;";
    m_weatherInfo->setStyleSheet(infoStyle);
    m_temperatureInfo->setStyleSheet(infoStyle);
    m_humidityInfo->setStyleSheet(infoStyle);
    m_windInfo->setStyleSheet(infoStyle);
    m_windDirectionInfo->setStyleSheet(infoStyle);
    m_visibilityInfo->setStyleSheet(infoStyle);
    m_rainfallInfo->setStyleSheet(infoStyle);
    m_gateStatusInfo->setStyleSheet(infoStyle);
    m_lightStatusInfo->setStyleSheet(infoStyle);
    
    contentLayout->addWidget(m_weatherIcon);
    contentLayout->addLayout(infoLayout);
    
    weatherScrollArea->setWidget(titleLabel);
    weatherScrollArea->setLayout(contentLayout);
    //weatherLayout->addStretch();  // 添加底部拉伸空间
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

    
    // 初始化新增标签样式
    // QVector<QLabel*> sensorLabels = {m_windDirectionInfo, m_visibilityInfo, m_rainfallInfo, m_gateStatusInfo, m_lightStatusInfo};
    // for(QLabel* label : sensorLabels) {
    //     label->setStyleSheet(infoStyle);
    // }
}

void Weather::setDeviceInfo(const QString &name, const QString &code, const QString &location,
                     const QString &address, const QString &video, const QString &remark, const QString &time)
{
    m_deviceName->setText("设备名称：" + name);
    m_deviceCode->setText("设备编码：" + code);
    m_deviceLocation->setText("设备位置：" + location);
    m_deviceAddress->setText("设备地址：" + address);
    m_videoAddress->setText("视频地址：" + video);
    m_deviceRemark->setText("设备备注：" + remark);
    m_creationTime->setText("创建时间：" + time);
}

void Weather::setWeatherIcon(const QString &iconPath)
{
    QPixmap pixmap(iconPath);
    if (!pixmap.isNull()) {
        m_weatherIcon->setPixmap(pixmap.scaled(m_weatherIcon->size(), Qt::KeepAspectRatio));
    }
}