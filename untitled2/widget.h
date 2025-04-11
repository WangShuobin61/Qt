#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QIcon>
#include <QLineEdit>
#include <QTextEdit>

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
public slots:
    //槽函数
    void onPushButton();
    void testSlote(QString s);
signals:
    void testSignal(QString s);

private:
    Ui::Widget *ui;
    QPushButton *btn;
    QPushButton *btn2;
    QPushButton *btn3;
    QPushButton *btn4;
    QLineEdit *lineEdit;
    QLineEdit *lineEdit2;
    QTextEdit *textEdit;
};



#endif // WIDGET_H

