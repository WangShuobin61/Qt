#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QIcon>
#include <QLineEdit>
#include <QTextEdit>
#include <QLabel>
#include <QCheckBox>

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
    //void onPushButton();
    //void testSlote(QString s);
signals:
    //void testSignal(QString s);

private:
    Ui::Widget *ui;
    QPushButton *btn1;
    QPushButton *btn2;
    QPushButton *btn3;
    QLineEdit *lineEdit1;
    QLineEdit *lineEdit2;
    QTextEdit *textEdit;
    QLabel *avatarLabel;
    QCheckBox *checkRemember;
    QCheckBox *checkAutoLogin;
};
#endif // WIDGET_H
