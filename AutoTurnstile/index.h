#ifndef INDEX_H
#define INDEX_H

#include "basewindow.h"
#include "weather.h"
#include "turnstile.h"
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
    void onOpenLightClicked();
    void onCloseLightClicked();
    void onStartCallClicked();
    void onDeviceCheckboxChanged(int state);

private:
    void setupUI();
    QLabel *titleLabel;
    QVBoxLayout *leftLayout; // 添加布局成员变量
    QPushButton *managerButton;
    QPushButton *exitButton;
    // 天气模块
    Weather *weather; // 天气组件成员变量
    QString lastSelectedDeviceID; // 最近选中的设备ID
    // 饼图相关成员函数
    QPieSeries* createClosureReleaseSeries();
    QPieSeries* createFaultAccidentSeries();

    QVector<QCheckBox*> deviceCheckboxes;  // 存储所有设备复选框

    struct DeviceInfo {
        QString deviceName;
        QString deviceCode;
        QString position;
        QString deviceAddress;
        QString videoAddress;
        QString remark;
        QString creationTime;
    };
    DeviceInfo getDeviceInfoByID(const QString& deviceID);
    
    QMap<QString, turnstile*> selectedDevices; // 存储选中的设备
    QMap<QString, turnstile*> devices; // 存储所有设备
public:
        // 天气信息接口方法
        // (方法声明已迁移至Weather类)
};

#endif // INDEX_H
