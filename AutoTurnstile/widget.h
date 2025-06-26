#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "index.h"
#include <QPropertyAnimation>
#include <QEvent>

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

    // 事件过滤器声明
    bool eventFilter(QObject *watched, QEvent *event) override;

private slots:
    void onLoginButtonClicked();
    void onCancelButtonClicked();
    void startButtonAnimation(QPushButton *button, double scale);

private:
    QLabel *titleLabel;
    QLabel *usernameLabel;
    QLabel *passwordLabel;
    QLineEdit *usernameEdit;
    QLineEdit *passwordEdit;
    QPushButton *loginButton;
    QPushButton *cancelButton;
    QVBoxLayout *mainLayout;
    Index *indexPage;

    QVBoxLayout *mainVerticalLayout;
    QVBoxLayout *loginFormLayout;
    QHBoxLayout *buttonLayout;

    // 按钮动画对象
    QPropertyAnimation *loginAnim;
    QPropertyAnimation *cancelAnim;
};

#endif // WIDGET_H
