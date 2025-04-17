// widget.h
#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkRequest>
#include <QtNetwork/QNetworkReply>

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
    void on_pushButton_clicked();
    void replyFinishedSlot();

private:
    Ui::Widget *ui;
    QNetworkAccessManager *manager; // 将 QNetworkAccessManager 作为成员变量
    QNetworkReply *reply;
};
#endif // WIDGET_H

// widget.cpp
#include "widget.h"
#include "ui_widget.h"
#include <QDebug>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
    , manager(new QNetworkAccessManager(this)) // 初始化 QNetworkAccessManager
{
    ui->setupUi(this);
}

Widget::~Widget()
{
    delete ui;
}

void Widget::on_pushButton_clicked()
{
    // 网页发出请求
    // 请求 url 对象
    QNetworkRequest request(QUrl(QString("http://www.nmc.cn/index.html")));
    // 设置请求头，模拟浏览器访问
    request.setHeader(QNetworkRequest::UserAgentHeader, "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/58.0.3029.110 Safari/537.3");
    // 发出请求
    reply = manager->get(request);
    // 等待数据请求完成并接收成功
    connect(reply, &QNetworkReply::finished, this, &Widget::replyFinishedSlot);
}

void Widget::replyFinishedSlot()
{
    // 读取数据
    if (reply->error()) {
        qDebug() << "结果出错：" << reply->errorString();
    } else {
        QByteArray res = reply->readAll();
        qDebug() << "结果：" << QString::fromUtf8(res);
    }
    reply->deleteLater(); // 释放 QNetworkReply 对象的内存
}
