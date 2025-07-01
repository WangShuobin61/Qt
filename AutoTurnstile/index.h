#ifndef INDEX_H
#define INDEX_H

#include "basewindow.h"
#include <QPushButton>
#include <QLabel>
#include <QGridLayout>
#include <QFrame>
#include <QtCharts>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>

//QT_CHARTS_USE_NAMESPACE // 使用 QtCharts 命名空间
class Index : public BaseWindow
{
    Q_OBJECT

public:
    explicit Index(QWidget *parent = nullptr);
    ~Index() = default;

private slots:
    void onManagerButtonClicked();
    void onExitButtonClicked();
    void onSelectAllClicked();
    void onInvertSelectionClicked();
    void onDeselectAllClicked();
    void onOpenRampClicked();
    void onCloseRampClicked();
    void onOpenAllClicked();

private:
    void setupUI();
    QLabel *titleLabel;
    QPushButton *managerButton;
    QPushButton *exitButton;
    // 添加天气信息相关成员变量
    QLabel *weatherIcon;
    QLabel *weatherInfo;
    QLabel *temperatureInfo;
    QLabel *humidityInfo;
    QLabel *windInfo;
    // 饼图相关成员函数
    QPieSeries* createClosureReleaseSeries();
    QPieSeries* createFaultAccidentSeries();

public:
    // 天气信息接口方法
    void setWeatherInfo(const QString &weather, const QString &temp, const QString &humidity, const QString &wind);
    void setWeatherIcon(const QString &iconPath);
    QString getWeatherInfo() const;
    QString getTemperature() const;
    QString getHumidity() const;
    QString getWind() const;
    QLabel* createInfoLabel(const QString &style);
};

#endif // INDEX_H
