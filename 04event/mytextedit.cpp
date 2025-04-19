#include "mytextedit.h"
#include <QFont>
#include <QDebug>
#include <QKeyEvent>
#include <QWheelEvent>

MyTextEdit::MyTextEdit(QWidget *parent):QTextEdit(parent)
{
    ctl_flag = 0;
}

void MyTextEdit::zoomIn()
{
    // 获取字体
    QFont font = this->font();
    int size = font.pointSize();
    size += 1;
    font.setPointSize(size);
    setFont(font);
    // 获取文本 文本字体更新
    QString s = this->toPlainText();
    this->clear();
    this->setText(s);
}

void MyTextEdit::zoomOut()
{
    // 获取字体
    QFont font = this->font();
    int size = font.pointSize();
    size -= 1;
    font.setPointSize(size);
    setFont(font);
    // 获取文本 文本字体更新
    QString s = this->toPlainText();
    this->clear();
    this->setText(s);
}

/*
void MyTextEdit::wheelEvent(QWheelEvent *event)
{
    qDebug() << "textEdit滚轮";
    if (ctl_flag) {
       // 按下ctl
        // 角度 向上滚轮 垂直角度>0
        if (event->angleDelta().y() > 0) {
            zoomIn();
        } else if (event->angleDelta().y() < 0) {
            zoomOut();
        }
    } else {
        // event->accept();
    }

}
*/
void MyTextEdit::keyPressEvent(QKeyEvent *event)
{
    int k = event->key();

    if (Qt::Key_Control == k) {
        qDebug() << "ctrl按下";
        ctl_flag = 1;
    } else
        ctl_flag = 0;

}
