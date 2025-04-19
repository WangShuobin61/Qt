#include "widget.h"
#include "ui_widget.h"

#include <QFile>
#include <QDebug>

Widget::Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Widget)
{
    ui->setupUi(this);
    creatJson();
}

Widget::~Widget()
{
    delete ui;
}

void Widget::creatJson()
{
    // 创建Json对象
    QJsonObject jsonObj;
    jsonObj["name"] = "json";
    jsonObj["age"] = 18;
    jsonObj["telephone"] = "13289348899";

    // 创建json数组
    QJsonArray jsonArr;
    jsonArr.append("c");
    jsonArr.append("c++");
    jsonArr.append("java");
    jsonArr.append("python");
    jsonArr.append(1024);

    // 将数组添加Json对象
    jsonObj["laug"] = jsonArr;

    // 将json对象转换文档
    QJsonDocument jsonDoc(jsonObj);

    // 将json文档转换未字符串
    QByteArray jsonData = jsonDoc.toJson(QJsonDocument::Indented);

    // 写入文件
    QFile file("./output.json");
    // 打开文件
    if (!file.open(QIODevice::WriteOnly)) {
        qDebug() << "output.json 文件打开失败";
        return;
    }
    // 写
    file.write(jsonData);
    // 关闭
    file.close();

}
