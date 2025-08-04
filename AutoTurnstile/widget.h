#ifndef WIDGET_H
#define WIDGET_H

#include "basewindow.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QCoreApplication>
#include <QProcess>
#include <QApplication>
#include <QDebug>
#include <QMainWindow>
#include "QPushButton"


class Widget : public BaseWindow
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void onLoginButtonClicked();
    void onCancelButtonClicked();

private:
    void setupUI();

    QLineEdit *usernameEdit;
    QLineEdit *passwordEdit;
    QPushButton *loginButton;
    QPushButton *cancelButton;
};

#endif // WIDGET_H
