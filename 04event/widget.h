#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include "mytextedit.h"

namespace Ui {
class Widget;
}

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(QWidget *parent = 0);
    ~Widget();

protected:
    // 鼠标双击
    virtual void mouseDoubleClickEvent(QMouseEvent *event);
    // 鼠标按下
    virtual void mousePressEvent(QMouseEvent *event);
    // 抬起
    virtual void mouseReleaseEvent(QMouseEvent *event);
    // 移进窗口
    virtual void enterEvent(QEvent *event);
    // 移出窗口
    virtual void leaveEvent(QEvent *event);
    // 滚轮
    virtual void wheelEvent(QWheelEvent *event);
    // 按键
    virtual void keyPressEvent(QKeyEvent *event);
    // 关闭
    virtual void closeEvent(QCloseEvent *event);
    // 事件过滤器
    bool eventFilter(QObject *watched, QEvent *event);

private:
    Ui::Widget *ui;
    MyTextEdit mytext;
};

#endif // WIDGET_H
