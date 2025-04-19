#ifndef MYTEXTEDIT_H
#define MYTEXTEDIT_H

#include <QWidget>
#include <QTextEdit>


class MyTextEdit : public QTextEdit
{
public:
    MyTextEdit(QWidget *parent = 0);
    void zoomIn();
    void zoomOut();
protected:
   // virtual void wheelEvent(QWheelEvent *event);
    virtual void keyPressEvent(QKeyEvent *event);
private:
    int ctl_flag;
};

#endif // MYTEXTEDIT_H
