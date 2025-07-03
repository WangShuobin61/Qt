#include "widget.h"
#include "ui_widget.h"
#include <QDebug>  // 用于调试输出

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    // 初始化垂直布局
    layout = new QVBoxLayout(this);
    setLayout(layout);  // 将布局设置给当前窗口

    // 创建标签
    QLabel *imageLabel = new QLabel(this);

    // 从资源文件加载图片
    QPixmap pixmap(":/open");

    // 检查图片是否加载成功
    if(pixmap.isNull()) {
        qDebug() << "图片加载失败，请检查路径和资源文件";
        imageLabel->setText("图片加载失败");
    } else {
        // 设置图片并保持比例缩放
        imageLabel->setPixmap(pixmap.scaled(300, 200, Qt::KeepAspectRatio));
        imageLabel->setAlignment(Qt::AlignCenter);  // 可选：居中对齐
    }

    // 添加到布局
    layout->addWidget(imageLabel);
}

Widget::~Widget()
{
    delete ui;
    // 注意：布局和其管理的控件会被Qt自动销毁，不需要手动删除
}
