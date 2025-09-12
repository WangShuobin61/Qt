// manager.h
#ifndef MANAGER_H
#define MANAGER_H

#include "basewindow.h"
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QList>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QSpinBox>
#include <QTextEdit>
#include <QSqlDatabase>
#include <QHeaderView>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QTimer>

class Manager : public BaseWindow
{
    Q_OBJECT

public:
    explicit Manager(QWidget *parent = nullptr);
    ~Manager() = default;

private slots:
    void onBackButtonClicked();

private:
    void loadDeviceData();

private:
    void setupUI();
    bool eventFilter(QObject *obj, QEvent *event) override;

    QLabel *titleLabel;
    QPushButton *backButton;
    QList<QLabel*> menuItems;
    QTableWidget *userTable;

    // 在Manager类私有成员部分添加
    QLineEdit *deviceCode;
    QLineEdit *deviceName;
    QLineEdit *geoLocation;
    QLineEdit *deviceIP;
    QWidget *rightContainer; // 右侧容器，用于显示内容
    QSpinBox *devicePort;
    QLineEdit *videoIP;
    QSpinBox *videoPort;
    QLineEdit *remarks;
    QPushButton *submitButton;
};

#endif // MANAGER_H
