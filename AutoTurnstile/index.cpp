#include "index.h"
#include "manager.h"
#include <QDebug>
#include <QScreen>
#include <QApplication>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QTimer>
#include <QtCharts>

Index::Index(QWidget *parent)
    : BaseWindow(parent)
{
    setWindowTitle("匝道口综合管控平台");
    setWindowSizeAndPosition(true); // 设置窗口大小并最大化
    setupUI();

    setWeatherInfo("晴", "25°C", "45%", "3级西北风");
    setWeatherIcon("qrc:/weather/resources/weather/晴.png");
}

void Index::setupUI()
{
    // 创建顶部标题标签
    titleLabel = createTitleLabel("匝道口综合管控平台", 24, 2);

    // 创建主垂直布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(10, 0, 10, 0);

    // 添加标题行
    mainLayout->addSpacing(10);
    mainLayout->addWidget(titleLabel);
    mainLayout->addSpacing(10);

    // 第二层：内容水平布局
    QWidget *contentContainer = new QWidget(this);
    contentContainer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    QHBoxLayout *contentLayout = new QHBoxLayout(contentContainer);
    contentLayout->setSpacing(10);
    contentLayout->setContentsMargins(0, 0, 0, 0);

    // 添加左右弹性空间确保居中
    contentLayout->addItem(new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum));

    // 左侧容器（占15%）
    QWidget *leftContainer = new QWidget(contentContainer);
    QVBoxLayout *leftLayout = new QVBoxLayout(leftContainer);
    leftLayout->setSpacing(10);
    leftLayout->setContentsMargins(0, 0, 0, 0);

    // 添加4个格子
for(int i = 0; i < 4; i++)
{
    if (i == 0) { // 第一个格子添加天气信息
        QWidget *weatherWidget = new QWidget(leftContainer);
        weatherWidget->setStyleSheet("border: 1px solid #2c3c76;"); // 外部边框
        QVBoxLayout *weatherLayout = new QVBoxLayout(weatherWidget);
        weatherLayout->setSpacing(5);
        weatherLayout->setContentsMargins(5, 5, 5, 5); // 增加内边距

        // 标题行
        QLabel *titleLabel = new QLabel("天气信息", weatherWidget);
        titleLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold; background: transparent;border: 1px solid #0f214f;");
        titleLabel->setAlignment(Qt::AlignCenter);
        titleLabel->setMinimumHeight(25);
        weatherLayout->addWidget(titleLabel);

        // 分隔线
        QFrame *divider = new QFrame(weatherWidget);
        divider->setFrameShape(QFrame::HLine);
        divider->setStyleSheet("background-color: #2c3c76; margin:0 5px;");
        divider->setFixedHeight(1);
        weatherLayout->addWidget(divider);

        // 内容区域
        QHBoxLayout *contentLayout = new QHBoxLayout();
        contentLayout->setContentsMargins(5, 0, 5, 0);

        // 天气图片
        weatherIcon = new QLabel(weatherWidget);
        weatherIcon->setFixedSize(40, 40);
        weatherIcon->setStyleSheet("background: transparent;border: 1px solid #0f214f;"); // 透明背景
        contentLayout->addWidget(weatherIcon);

        // 信息列表
        QVBoxLayout *infoLayout = new QVBoxLayout();
        infoLayout->setSpacing(2);
        infoLayout->setContentsMargins(0, 0, 0, 0);

        // 统一设置信息标签样式 - 透明背景
        QString infoStyle = "color: white; font-size: 12px; margin:2px 0; background: transparent;border: 1px solid #0f214f;";
        weatherInfo = createInfoLabel(infoStyle);
        temperatureInfo = createInfoLabel(infoStyle);
        humidityInfo = createInfoLabel(infoStyle);
        windInfo = createInfoLabel(infoStyle);

        infoLayout->addWidget(weatherInfo);
        infoLayout->addWidget(temperatureInfo);
        infoLayout->addWidget(humidityInfo);
        infoLayout->addWidget(windInfo);

        contentLayout->addLayout(infoLayout);
        weatherLayout->addLayout(contentLayout);
        leftLayout->addWidget(weatherWidget);
    }
    else if (i == 1 || i == 2) {
        // 创建饼图容器
        QWidget *chartContainer = new QWidget(leftContainer);
        chartContainer->setStyleSheet("border: 1px solid #2c3c76; background: transparent;");
        QVBoxLayout *chartLayout = new QVBoxLayout(chartContainer);
        chartLayout->setSpacing(5);
        chartLayout->setContentsMargins(5, 5, 5, 5);

        // 创建标题标签
        QString chartTitle;
        QPieSeries *series = new QPieSeries();

        if (i == 1) {
            // "封闭/放行统计"饼图
            chartTitle = "封闭/放行统计";

            // 添加图例数据
            QPieSlice *sliceClose = series->append("匝道封闭", 35);
            sliceClose->setColor(QColor("#e74c3c")); // 红色
            sliceClose->setLabelVisible(true);

            QPieSlice *sliceOpen = series->append("匝道放行", 65);
            sliceOpen->setColor(QColor("#2ecc71")); // 绿色
            sliceOpen->setLabelVisible(true);

        } else if (i == 2) {
            // "故障/事故统计"饼图
            chartTitle = "故障/事故统计";

            // 添加图例数据
            QPieSlice *sliceError = series->append("通信异常", 15);
            sliceError->setColor(QColor("#f1c40f")); // 黄色
            sliceError->setLabelVisible(true);

            QPieSlice *sliceFault = series->append("设备故障", 10);
            sliceFault->setColor(QColor("#e67e22")); // 橙色
            sliceFault->setLabelVisible(true);

            QPieSlice *sliceNormal = series->append("正常工作", 75);
            sliceNormal->setColor(QColor("#27ae60")); // 深绿
            sliceNormal->setLabelVisible(true);
        }

        // 设置饼图标签样式
        series->setLabelsVisible(false);
        series->setLabelsPosition(QPieSlice::LabelOutside);

        // 创建图表
        QChart *chart = new QChart();//设置图表大小
        chart->addSeries(series);//设置图表大小
        //chart->setTitle(chartTitle);//设置图表标题
        chart->setTitleFont(QFont("微软雅黑", 10, QFont::Bold));
        chart->setTitleBrush(Qt::white);
        chart->legend()->setVisible(true);//设置图例不可见
        chart->legend()->setAlignment(Qt::AlignBottom);
        chart->legend()->setLabelColor(Qt::white);
        chart->setBackgroundVisible(false);//设置图表背景透明

        // 创建图表视图
        QChartView *chartView = new QChartView(chart);
        chartView->setRenderHint(QPainter::Antialiasing);
        chartView->setStyleSheet("background: transparent; border: none;");

        // 创建标题标签
        QLabel *titleLabel = new QLabel(chartTitle, chartContainer);
        titleLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold; background: transparent;border: 1px solid #0f214f;");
        titleLabel->setAlignment(Qt::AlignCenter);
        titleLabel->setMinimumHeight(25);

        // 分隔线
        QFrame *divider = new QFrame(chartContainer);
        divider->setFrameShape(QFrame::HLine);
        divider->setStyleSheet("background-color: #2c3c76; margin:0 5px;");
        divider->setFixedHeight(1);

        // 添加组件到布局
        chartLayout->addWidget(titleLabel);
        chartLayout->addWidget(divider);
        chartLayout->addWidget(chartView);

        // 设置饼图容器比例
        chartContainer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        QHBoxLayout* chartWrapperLayout = new QHBoxLayout();
        chartWrapperLayout->addWidget(chartContainer, 20);
        leftLayout->addLayout(chartWrapperLayout, 1);
    }
    else { // 其他格子保持原样
        QWidget *cell = new QWidget(leftContainer);
        cell->setStyleSheet("border: 1px solid #2c3c76;");
        leftLayout->addWidget(cell, 1);
    }
}

    contentLayout->addWidget(leftContainer, 15);

    // 中间容器（占70%）
    QWidget *centerContainer = new QWidget(contentContainer);
    centerContainer->setStyleSheet("border: 1px solid #2c3c76;");
    contentLayout->addWidget(centerContainer, 70);

    // 右侧容器（占15%）
    QWidget *rightContainer = new QWidget(contentContainer);
    QVBoxLayout *rightLayout = new QVBoxLayout(rightContainer);
    rightLayout->setSpacing(10);
    rightLayout->setContentsMargins(0, 0, 0, 0);

    // 第一行占60%
    QWidget *rightCell1 = new QWidget(rightContainer);
    rightCell1->setStyleSheet("border: 1px solid #2c3c76;");
    rightLayout->addWidget(rightCell1, 6);

    // 第二行占30% - 设备控制区域
    QWidget *deviceControlContainer = new QWidget(rightContainer);
    deviceControlContainer->setStyleSheet("border: 1px solid #2c3c76;");
    QVBoxLayout *deviceControlLayout = new QVBoxLayout(deviceControlContainer);
    deviceControlLayout->setSpacing(10);
    deviceControlLayout->setContentsMargins(10, 10, 10, 10);

    // 添加设备控制标题
    QLabel *deviceControlTitle = new QLabel("设备控制", deviceControlContainer);
    deviceControlTitle->setStyleSheet("color: white; font-size: 18px; font-weight: bold;");
    deviceControlTitle->setAlignment(Qt::AlignCenter);
    deviceControlLayout->addWidget(deviceControlTitle);

    // 添加分割线
    QFrame *divider = new QFrame(deviceControlContainer);
    divider->setFrameShape(QFrame::HLine);
    divider->setFrameShadow(QFrame::Sunken);
    divider->setStyleSheet("background-color: #2c3c76;");
    deviceControlLayout->addWidget(divider);

    // 创建按钮网格布局
    QGridLayout *buttonGridLayout = new QGridLayout();
    buttonGridLayout->setSpacing(10);

    // 创建左侧按钮（蓝色）
    QPushButton *selectAllButton = new QPushButton("全选", deviceControlContainer);
    QPushButton *invertSelectionButton = new QPushButton("反选", deviceControlContainer);
    QPushButton *deselectAllButton = new QPushButton("全不选", deviceControlContainer);

    // 设置左侧按钮样式（蓝色）
    QString blueButtonStyle = "QPushButton {"
                              "    background-color: #4ea1fe;"
                              "    color: white;"
                              "    border: none;"
                              "    padding: 8px 15px;"
                              "    font-size: 14px;"
                              "    border-radius: 5px;"
                              "}"
                              "QPushButton:hover {"
                              "    background-color: #3a8ae0;"
                              "}"
                              "QPushButton:pressed {"
                              "    background-color: #2a7acd;"
                              "}";

    selectAllButton->setStyleSheet(blueButtonStyle);
    invertSelectionButton->setStyleSheet(blueButtonStyle);
    deselectAllButton->setStyleSheet(blueButtonStyle);

    // 创建右侧按钮（绿色）
    QPushButton *openRampButton = new QPushButton("开放匝道", deviceControlContainer);
    QPushButton *closeRampButton = new QPushButton("封闭匝道", deviceControlContainer);
    QPushButton *openAllButton = new QPushButton("一键开放", deviceControlContainer);

    // 设置右侧按钮样式（绿色）
    QString greenButtonStyle = "QPushButton {"
                               "    background-color: #71bd1d;"
                               "    color: white;"
                               "    border: none;"
                               "    padding: 8px 15px;"
                               "    font-size: 14px;"
                               "    border-radius: 5px;"
                               "}"
                               "QPushButton:hover {"
                               "    background-color: #5fa81a;"
                               "}"
                               "QPushButton:pressed {"
                               "    background-color: #4d9517;"
                               "}";

    openRampButton->setStyleSheet(greenButtonStyle);
    closeRampButton->setStyleSheet(greenButtonStyle);
    openAllButton->setStyleSheet(greenButtonStyle);

    // 添加按钮到网格布局
    buttonGridLayout->addWidget(selectAllButton, 0, 0);
    buttonGridLayout->addWidget(openRampButton, 0, 1);
    buttonGridLayout->addWidget(invertSelectionButton, 1, 0);
    buttonGridLayout->addWidget(closeRampButton, 1, 1);
    buttonGridLayout->addWidget(deselectAllButton, 2, 0);
    buttonGridLayout->addWidget(openAllButton, 2, 1);

    // 添加按钮网格到设备控制布局
    deviceControlLayout->addLayout(buttonGridLayout);
    rightLayout->addWidget(deviceControlContainer, 3);

    // 第三行占10% - 容纳两个按钮
    QWidget *buttonRow = new QWidget(rightContainer);
    QHBoxLayout *buttonRowLayout = new QHBoxLayout(buttonRow);
    buttonRowLayout->setSpacing(10);
    buttonRowLayout->setContentsMargins(5, 5, 5, 5);

    // 创建管理页面按钮
    managerButton = new QPushButton("管理页面", buttonRow);
    QString managerButtonStyle = "QPushButton {"
                                 "    background-color: #2ecc71;"
                                 "    color: white;"
                                 "    border: none;"
                                 "    padding: 8px 15px;"
                                 "    font-size: 16px;"
                                 "    border-radius: 8px;"
                                 "}"
                                 "QPushButton:hover {"
                                 "    background-color: #27ae60;"
                                 "}"
                                 "QPushButton:pressed {"
                                 "    background-color: #219653;"
                                 "}";
    managerButton->setStyleSheet(managerButtonStyle);

    // 创建退出系统按钮
    exitButton = new QPushButton("退出系统", buttonRow);
    QString exitButtonStyle = "QPushButton {"
                              "    background-color: #e74c3c;"
                              "    color: white;"
                              "    border: none;"
                              "    padding: 8px 15px;"
                              "    font-size: 16px;"
                              "    border-radius: 8px;"
                              "}"
                              "QPushButton:hover {"
                              "    background-color: #c0392b;"
                              "}"
                              "QPushButton:pressed {"
                              "    background-color: #922b21;"
                              "}";
    exitButton->setStyleSheet(exitButtonStyle);

    buttonRowLayout->addWidget(managerButton);
    buttonRowLayout->addWidget(exitButton);
    rightLayout->addWidget(buttonRow, 1);

    contentLayout->addWidget(rightContainer, 15);
    contentLayout->addItem(new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum));

    mainLayout->addWidget(contentContainer, 1);

    // 为所有按钮设置动画
    QList<QPushButton*> allButtons = {
        managerButton,
        exitButton,
        selectAllButton,
        invertSelectionButton,
        deselectAllButton,
        openRampButton,
        closeRampButton,
        openAllButton
    };

    for (QPushButton* button : allButtons) {
        setupButtonAnimation(button);
    }

    // 连接信号和槽
    connect(managerButton, &QPushButton::clicked, this, &Index::onManagerButtonClicked);
    connect(exitButton, &QPushButton::clicked, this, &Index::onExitButtonClicked);
    connect(selectAllButton, &QPushButton::clicked, this, &Index::onSelectAllClicked);
    connect(invertSelectionButton, &QPushButton::clicked, this, &Index::onInvertSelectionClicked);
    connect(deselectAllButton, &QPushButton::clicked, this, &Index::onDeselectAllClicked);
    connect(openRampButton, &QPushButton::clicked, this, &Index::onOpenRampClicked);
    connect(closeRampButton, &QPushButton::clicked, this, &Index::onCloseRampClicked);
    connect(openAllButton, &QPushButton::clicked, this, &Index::onOpenAllClicked);
}

QLabel* Index::createInfoLabel(const QString &style)
{
    QLabel *label = new QLabel("--", this);
    label->setStyleSheet(style);
    return label;
}

void Index::onManagerButtonClicked()
{
    qDebug() << "管理页面按钮被点击";
    Manager *managerWindow = new Manager();
    managerWindow->show();
    close();
}

void Index::onExitButtonClicked()
{
    qDebug() << "退出系统按钮被点击";
    close();
}

void Index::onSelectAllClicked()
{
    qDebug() << "全选按钮被点击";
}

void Index::onInvertSelectionClicked()
{
    qDebug() << "反选按钮被点击";
}

void Index::onDeselectAllClicked()
{
    qDebug() << "全不选按钮被点击";
}

void Index::onOpenRampClicked()
{
    qDebug() << "开放匝道按钮被点击";
}

void Index::onCloseRampClicked()
{
    qDebug() << "封闭匝道按钮被点击";
}

void Index::onOpenAllClicked()
{
    qDebug() << "一键开放按钮被点击";
}

// 实现天气信息接口方法
void Index::setWeatherInfo(const QString &weather, const QString &temp, const QString &humidity, const QString &wind)
{
    weatherInfo->setText("天气: " + weather);
    temperatureInfo->setText("温度: " + temp);
    humidityInfo->setText("湿度: " + humidity);
    windInfo->setText("风力: " + wind);
}

void Index::setWeatherIcon(const QString &iconPath)
{
    QPixmap pixmap(iconPath);
    if (!pixmap.isNull()) {
        weatherIcon->setPixmap(pixmap.scaled(weatherIcon->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
}

QString Index::getWeatherInfo() const { return weatherInfo->text().remove(0, 4); }
QString Index::getTemperature() const { return temperatureInfo->text().remove(0, 4); }
QString Index::getHumidity() const { return humidityInfo->text().remove(0, 4); }
QString Index::getWind() const { return windInfo->text().remove(0, 4); }

