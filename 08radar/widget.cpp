#include "widget.h"
#include "ui_widget.h"
#include <QPainter>



Widget::Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Widget)
{
    ui->setupUi(this);
    // 窗口大小
    this->resize(800, 600);
    startAngle = 30;

    // 定时器
    timer = new QTimer(this);

    // 连接timer的信号与槽
    connect(timer, &QTimer::timeout, [=]() {
        // 更新开始的角度
        startAngle += 30;
        if (startAngle >= 360)
            startAngle = 0;
        update();
    });

    // 每隔100毫秒产生一个信号timeout
    timer->setInterval(100);
    timer->start();
}

Widget::~Widget()
{
    delete ui;
}

void Widget::paintEvent(QPaintEvent *event)
{
    // 画家
    QPainter painter(this);
    int r;

    // 设置画笔画刷
    QBrush brush(Qt::NoPen);
    painter.setBrush(brush);
    painter.drawRect(rect());

    // 坐标平移到窗口的中央
    painter.translate(rect().center());

    // 画7个圆
    // 最小圆
    r = height() / 2 / 7;

    // 设置画笔
    QPen pen(Qt::blue);
    painter.setPen(pen);
    // 无画刷
    painter.setBrush(Qt::NoBrush);
    for (int i = 1; i <= 7; i++) {
        painter.drawEllipse(QPoint(0, 0), r * i, r * i);
    }
    // 画线
   painter.drawLine(-(r * 7), 0, r * 7, 0);
   painter.drawLine(0, -(r * 7), 0, r * 7);

   // 扇形渐变
   QConicalGradient conical(0, 0, -startAngle);
   conical.setColorAt(0, QColor(0, 0, 255, 100));
   conical.setColorAt(1, QColor(0, 0, 220, 0));
   conical.setColorAt(0.0, QColor(0, 0, 255, 80));
   conical.setColorAt(1.0, QColor(0, 0, 255, 0));

   painter.setBrush(conical);
   painter.setPen(Qt::NoPen);
   // 外切矩形的起始坐标和宽度和高度
   painter.drawPie(-r * 7, -r * 7, r * 7 * 2, r * 7 * 2, \
                   -startAngle * 16, 50 * 16);

}
