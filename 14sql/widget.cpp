#include "widget.h"
#include "ui_widget.h"
#include <QMessageBox>
#include <QDebug>

Widget::Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Widget)
{
    ui->setupUi(this);
    db = new QSqlDatabase;

    testSql();
}

Widget::~Widget()
{
    delete ui;
}

void Widget::testSql()
{
    // 创建一个数据库句柄
    *db = QSqlDatabase::addDatabase("QSQLITE");
    // 设置数据库名
    db->setDatabaseName("login.db");
    // 打开数据库
    if (!db->open()) {
        QMessageBox::information(this, QString("数据库打开"), QString("数据库打开失败"));
    } else {
        qDebug() << "打开成功";
    }
    // 登录表创建
    query = new QSqlQuery; // 默认关联成功打开数据库
    if (!query->exec\
            ("create table if not exists loginTable(count text, password text)")) {
        QMessageBox::information(this, QString("表"), QString("表创建失败"));
    } else {
        qDebug() << "成功创建loginTable";
    }

}

void Widget::on_pushButton_clicked()
{
    // 插入
    QString sql = QString("insert into loginTable values('%1', '%2')").arg(ui->cntLineEdit->text(), \
                                                                           ui->pwdLineEdit->text());
    if (query->exec(sql)) {
        qDebug() << "插入一条数据";
    } else {
        QMessageBox::information(this, QString("表"), QString("数据插入失败"));
    }
}
