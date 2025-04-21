#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
}

Widget::~Widget()
{
    delete ui;
}
//鼠标单击事件
void Widget::mouseDoubleClickEvent(QMouseEvent *event)
{
    qDebug()<<"mouseDoubleCLiekEvent";
}
//鼠标双击事件
void Widget::mousePressEvent(QMouseEvent *event)
{
    qDebug()<<"pressEvent";
}
//鼠标按下事件
void Widget::mouseReleaseEvent(QMouseEvent *event)//鼠标释放事件
{
    qDebug()<<"releadEvent";
}
//鼠标释放事件
void Widget::mouseMoveEvent(QMouseEvent *event)//鼠标移动事件
{
    qDebug()<<"moveEvent";
}


