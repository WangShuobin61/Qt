#pragma once

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class test2;
}
QT_END_NAMESPACE

class test2 : public QWidget
{
    Q_OBJECT

public:
    test2(QWidget *parent = nullptr);
    ~test2();

private:
    Ui::test2 *ui;
};
