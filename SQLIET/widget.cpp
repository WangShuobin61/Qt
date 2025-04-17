#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
}

Widget::~Widget()
{
    delete ui;
}
void Widget::testSql()
{
    //创建数据库句柄

    //设置数据库名
    //打开数据库
}

void Widget::on_pushButton_clicked()
{

}

