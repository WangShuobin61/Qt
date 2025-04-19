#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Widget)
{
    ui->setupUi(this);

    btn1 = new QPushButton(QString("1"), this);
    btn2 = new QPushButton(QString("2"), this);
    btn3 = new QPushButton(QString("3"), this);

    mainLayout = new QGridLayout;
    mainLayout->addWidget(btn1, 1, 1, 1, 1);
    mainLayout->addWidget(btn2, 1, 2, 1, 1);
    mainLayout->addWidget(btn3, 2, 1, 1, 2);

    this->setLayout(mainLayout);

}

Widget::~Widget()
{
    delete ui;
}

