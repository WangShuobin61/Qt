#include "widget.h"
#include "ui_widget.h"
#include "QIcon"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    okBtn = new QPushButton();
    okBtn->setText(QString("史新超"));
    okBtn->setParent(this);
    //窗口大小
    resize(800,600);
    setWindowTitle("史欣欣");
    setWindowIcon(QIcon(":/new/prefix1/imgs/shi.png"));
}

Widget::~Widget()
{
    delete ui;
}
