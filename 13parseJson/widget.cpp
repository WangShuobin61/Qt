#include "widget.h"
#include "ui_widget.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>

Widget::Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Widget)
{
    ui->setupUi(this);
    connect(ui->pushButton, &QPushButton::clicked, \
            this, &Widget::on_pushButton_clicked);
}

Widget::~Widget()
{
    delete ui;
}

void Widget::on_pushButton_clicked()
{
    // 读取json文件
    QFile file("D:/emb2024/emb20241224/Qt/13parseJson/output.json");
    // 打开文件
    file.open(QIODevice::ReadOnly);
    QByteArray rawData = file.readAll();
    file.close();

    // 解析
    // QByteArray转换为QJsonDocument
    QJsonDocument jsonDoc = QJsonDocument::fromJson(rawData);
    // 保证doc不是空的并且包含json对象
    if (!jsonDoc.isNull() && jsonDoc.isObject()) {
        // jsondoc转换为QJsonObject
        QJsonObject jsonObj = jsonDoc.object();
        QString nameStr = jsonObj["name"].toString();
        int age = jsonObj["age"].toInt();
        QString telStr = jsonObj["telephone"].toString();
        qDebug() << nameStr;
        qDebug() << age;
        qDebug() << telStr;
        // 读出jsonArr
        if (jsonObj.contains("laug") && jsonObj["laug"].isArray()) {
            QJsonArray arr= jsonObj["laug"].toArray();
            // 遍历数组
            for (QJsonValue val : arr) {
                switch (val.type()) {
                case QJsonValue::Double:
                    qDebug() << QString::number(val.toDouble());
                    break;
                case QJsonValue::String:
                    qDebug() << val.toString();
                case QJsonValue::Object:
                    qDebug() << "Object";
                    break;
                default:
                    break;
                }

            }

        }
    }
}
