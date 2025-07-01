// manager.h
#ifndef MANAGER_H
#define MANAGER_H

#include "basewindow.h"
#include "database.h"
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QList>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QSpinBox>
#include <QTextEdit>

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
    QLineEdit *deviceName;
    QLineEdit *geoLocation;
    QLineEdit *deviceIP;
    QSpinBox *devicePort;
    QLineEdit *videoIP;
    QSpinBox *videoPort;
    // 修改备注字段类型
    QLineEdit *remarks;
    QPushButton *submitButton;
};

#endif // MANAGER_H
