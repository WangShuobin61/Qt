#include "widget.h"
#include "ui_widget.h"
#include <QLinearGradient>
#include <QPainter>

Widget::Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Widget)
{
    ui->setupUi(this);
}

Widget::~Widget()
{
    delete ui;
}

void Widget::paintEvent(QPaintEvent *event)
{
    // 创建渐变对象
    QLinearGradient linear(0, 0, this->height(), this->width()); // 起始点(0,0) 终止点(100, 100)
    // 设置颜色停靠点
    linear.setColorAt(0.0, Qt::red);
    linear.setColorAt(1.0, Qt::yellow);
    // 设置画刷
    QBrush brush(linear);
    // 创建画家
    QPainter painter(this);
    painter.setBrush(brush);
    painter.setPen(Qt::NoPen); // 没有边框
    painter.drawRect(this->rect());
}

