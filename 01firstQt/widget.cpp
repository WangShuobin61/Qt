#include "widget.h"
#include "ui_widget.h"
#include <QIcon>
#include <QPalette>
#include <QBoxLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>

Widget::Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Widget)
{
    ui->setupUi(this);
    // 创建按钮对象
    okBtn = new QPushButton(); // 默认构造方法
    okBtn->setText(QString("确定"));
    okBtn->setParent(this);

    okBtn->setStyleSheet(QString("QPushButton { background-color: blue; color: white; }"
                                 "QPushButton:hover { background-color: darkblue; }"
                                 "QPushButton:pressed { background-color: navy; }"));

    // 当行输入
    lineEdit = new QLineEdit(this);
    lineEdit->move(50, 100);
    // 密码
    // lineEdit->setEchoMode(QLineEdit::Password);
    // 设置字体
    QFont font;
    font.setPixelSize(24);
    font.setBold(true);
    lineEdit->setFont(font);
    okBtn->setFont(font);

    // 多行编辑
    textEdit = new QTextEdit(this);
    textEdit->move(50, 150);

    // 单选
    rb = new QRadioButton(QString("红色"), this);
    ckb = new QCheckBox(QString("记住密码"), this);
    rb->move(50, 380);
    ckb->move(150, 380);

    // 窗口大小
    resize(800, 600);
    // 设置窗口的图标
    QIcon ic(QString(":/new/prefix1/imgs/window_icon.png"));
    setWindowIcon(ic);
    // 标题
    setWindowTitle(QString("这是我第一个Qt应用"));

    // 背景图片
    QPalette plt;
    plt.setBrush(QPalette::Background, \
                 QBrush(QPixmap(QString(":/new/prefix1/imgs/bg.png")).scaled(800, 600)));
    setPalette(plt);

    // 信号与槽
    connect(okBtn, &QPushButton::clicked, this, &Widget::onPushButton);
    connect(lineEdit, &QLineEdit::returnPressed, this, &Widget::lineEditEnter);
    connect(this, &Widget::testSignal, this, &Widget::testSlots);

    // 布局
    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addWidget(lineEdit);
    mainLayout->addWidget(textEdit);
    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addWidget(rb);
    btnLayout->addWidget(ckb);
    btnLayout->addWidget(okBtn);
    mainLayout->addLayout(btnLayout);

    // 布局边距
    mainLayout->setContentsMargins(50, 80, 50, 80);
    btnLayout->setContentsMargins(30, 5, 30, 5);

    this->setLayout(mainLayout);

}

Widget::~Widget()
{
    // 销毁按钮
    delete ui;
}

void Widget::onPushButton()
{
    // 点击pushButton按钮，显示在TextEdit "hello world"
    textEdit->setText(QString("hello world"));
    // 发射信号
    emit testSignal(QString("这是自定义的信号"));
}


void Widget::lineEditEnter()
{
    textEdit->clear();
    textEdit->setFocus();
}

void Widget::testSlots(QString s)
{
    lineEdit->setText(s);
}
