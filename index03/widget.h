#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QMessageBox>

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

private slots:
    void passwordShowHide();
    void accountTextChange(const QString& text);
    void passwordTextChange(const QString& text);

private:
    Ui::Widget *ui;
    QLineEdit *accountLineEdit;
    QLineEdit *passwordLineEdit;
    QPushButton *passwordShow;
    QPushButton *loginButton;
    QLineEdit *accountLineEdit2;
    QLineEdit *passwordLineEdit2;
    QLineEdit *passwordLineEdit3;
    QPushButton *passwordShow2;
    QPushButton *passwordShow3;
    QLabel *display1;
    QLabel *display2;
    QLabel *display3;
    QLabel *display4;
    QLabel *display5;
};
#endif // WIDGET_H
