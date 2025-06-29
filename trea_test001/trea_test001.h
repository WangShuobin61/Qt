#pragma once

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class trea_test001;
}
QT_END_NAMESPACE

class trea_test001 : public QWidget
{
    Q_OBJECT

public:
    trea_test001(QWidget *parent = nullptr);
    ~trea_test001();

private:
    Ui::trea_test001 *ui;
};
