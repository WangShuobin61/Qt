#include "widget.h"
#include "ui_widget.h"
#include <QRadialGradient>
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
    // 径向渐变对象
    //QRadialGradient radia(200, 150, 150); // 圆心(50, 50) 半径80
    QRadialGradient radia(this->width()/2, this->height()/2, this->height()/2); // 圆心(50, 50) 半径80
    // 设置颜色
    radia.setColorAt(0.0, Qt::green); // 中心颜色
    radia.setColorAt(1.0, Qt::black); // 外围颜色
    // 画刷
    QBrush brush(radia);
    // 画家
    QPainter painter(this);
    painter.setBrush(brush);
    painter.setPen(Qt::NoPen);
    painter.drawRect(this->rect());
}
