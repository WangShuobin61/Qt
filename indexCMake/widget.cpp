#include "widget.h"
#include "ui_widget.h"
#include "registerwidget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
    , registerWidget(new RegisterWidget(this))  // 初始化 registerWidget 指针
{
    ui->setupUi(this);
}

Widget::~Widget()
{
    delete ui;
    delete registerWidget;  // 释放 registerWidget 指针
}

void Widget::on_loginButton_clicked()
{

}

void Widget::on_resButton_clicked()
{
    this->hide(); // 隐藏当前界面
    //registerWidget->show(); // 显示注册界面
}
