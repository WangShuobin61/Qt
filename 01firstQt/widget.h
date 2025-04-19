#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QTextEdit>
#include <QRadioButton>
#include <QCheckBox>

namespace Ui {
class Widget;
}

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(QWidget *parent = 0);
    ~Widget();
public slots:
    // 槽函数
    void onPushButton(void);
    void lineEditEnter(void);
    void testSlots(QString s);

signals:
    void testSignal(QString s);

private:
    Ui::Widget *ui;
    // 按钮成员
    QPushButton *okBtn;
    QLineEdit *lineEdit;
    QTextEdit *textEdit;
    QRadioButton *rb;
    QCheckBox *ckb;
};

#endif // WIDGET_H
