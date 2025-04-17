#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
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
    //创建JSON对象
    QJsonObject jsonObj;
    jsonObj["name"] = "史新超";
    jsonObj["age"] = 18;
    jsonObj["telephone"] = "+86 1935986598";
    //创建JSON数组
    QJsonArray jsonArr;
    jsonArr.append("c");
    jsonArr.append("cpp");
    jsonArr.append("java");
    jsonArr.append("python");
    jsonArr.append(1024);
    jsonArr.append(2048);
    //将数组添加到JSON对象
    jsonObj["arr1"] = jsonArr;
    //将JSON对象转文档
    QJsonDocument jsonDoc(jsonObj);
    //将JSON文档转字符串
    QByteArray jsonData = jsonDoc.toJson(QJsonDocument::Indented);
    //写入文件
    QFile file("./output123456.json");
    //打开文件
    if(!file.open(QIODevice::WriteOnly)){
        qDebug() << "output.josn文件打开失败！";
        return;
    }
    //写
    file.write(jsonData);
    file.close();
}
