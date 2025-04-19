#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Widget)
{
    ui->setupUi(this);

    lb1 = new QLabel(this);
    lb1->setText(QString("头像"));
    le1 = new QLineEdit(this);

    // 表单布局
    flt = new QFormLayout;
    flt->addRow(tr("&头像"), lb1);
    flt->addRow(tr("&账号:"), le1);
    this->setLayout(flt);
}

Widget::~Widget()
{
    delete ui;
}
