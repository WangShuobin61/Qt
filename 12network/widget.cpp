#include "widget.h"
#include "ui_widget.h"

#include <QDebug>
#include <QUrl>

Widget::Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Widget)
{
    ui->setupUi(this);
    // 网络请求访问对象
   manager = new  QNetworkAccessManager(this);
   // 请求url对象
   request = new QNetworkRequest(QUrl(QString("http://www.nmc.cn/rest/province")));
}

Widget::~Widget()
{
    delete ui;
}

void Widget::on_okBtn_clicked()
{
    // 网页发出请求

    // 发出请求
    reply = manager->get(*request);

    // 等待数据请求完成并接收成功
    connect(reply, &QNetworkReply::finished, this, &Widget::replyFinishedSlot);

}

void Widget::replyFinishedSlot()
{
    qDebug() << "replyFinished";
    // 读取数据
    if (reply->error()) {
        qDebug() << "请求数据出错:" << reply->errorString();
    } else {
        QByteArray res = reply->readAll();
        qDebug() << "结果:" << QString::fromUtf8(res);
    }
}
