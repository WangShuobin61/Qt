#include "trea_test001.h"
#include "./ui_trea_test001.h"

trea_test001::trea_test001(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::trea_test001)
{
    ui->setupUi(this);
}

trea_test001::~trea_test001()
{
    delete ui;
}
