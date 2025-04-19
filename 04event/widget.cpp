#include "widget.h"
#include "ui_widget.h"
#include <QDebug>
#include <QKeyEvent>
#include <QMessageBox>
#include <QWheelEvent>

Widget::Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Widget)
{
    ui->setupUi(this);
    mytext.setParent(this);
    // 安装事件过滤器
    mytext.installEventFilter(this);
}

Widget::~Widget()
{
    delete ui;
}



void Widget::mouseDoubleClickEvent(QMouseEvent *event)
{
    qDebug() << "mouseDoubleCliekEvent";
}

void Widget::mousePressEvent(QMouseEvent *event)
{
    qDebug() << "pressEvent";
}

void Widget::mouseReleaseEvent(QMouseEvent *event)
{
    qDebug() << "releadEvent";
}

void Widget::enterEvent(QEvent *event)
{
    qDebug() << "移进窗口";
}

void Widget::leaveEvent(QEvent *event)
{
    qDebug() << "移出窗口";
}

void Widget::wheelEvent(QWheelEvent *event)
{
    qDebug() << "滚动滑轮";
}

void Widget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_A:
        qDebug() << "向左移动";
        break;
    case Qt::Key_D:
        qDebug() << "向右移动";
        break;
    case Qt::Key_W:
        qDebug() << "变换图形";
        break;
    case Qt::Key_S:
        qDebug() << "加速";
        break;
    default:
        break;
    }
}

void Widget::closeEvent(QCloseEvent *event)
{
    int ret = QMessageBox::question(this, QString("关闭"), QString("你确定要关闭吗"),
                          QMessageBox::Yes, QMessageBox::No);
    if (QMessageBox::Yes == ret) {
        event->accept();
    } else {
        event->ignore();
    }
}

bool Widget::eventFilter(QObject *watched, QEvent *event)
{
    // 拦截 MyTextEdit对象的滚轮事件
    // 多态指针强转
   // QWheelEvent *e = dynamic_cast <QWheelEvent *>event;
    if (event->type() == QEvent::Wheel) {
        qDebug() << "过滤";
        QWheelEvent *e = dynamic_cast <QWheelEvent *>(event);
        if (e->angleDelta().y() > 0) {
            mytext.zoomIn();
        } else if (e->angleDelta().y() < 0) {
            mytext.zoomOut();
        }

        return true; // 拦截了 不需要分发
    }
    return false;  // 为拦截
}


