#include "widget.h"
#include "ui_widget.h"
#include <QPainter>
#include <QDebug>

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
    qDebug() << "paintEvent 调用了";
    // 画家
    QPainter painter(this);
    // 设置画笔和画刷
    painter.setPen(Qt::red); // 画笔颜色
    painter.setBrush(Qt::yellow); // 画刷颜色
    painter.drawLine(0, 0, 100, 100); // 画线
    painter.drawRect(150, 10, 100, 100); // 画矩形
    painter.drawText(20, 50, QString("测试"));
}
