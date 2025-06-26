#include "widget.h"
#include <QDebug>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    // 设置窗口标题
    setWindowTitle("登录系统");

    // 创建控件
    titleLabel = new QLabel("欢迎使用门禁系统", this);
    usernameLabel = new QLabel("用户名:", this);
    passwordLabel = new QLabel("密码:", this);
    usernameEdit = new QLineEdit(this);
    passwordEdit = new QLineEdit(this);
    loginButton = new QPushButton("登录", this);
    cancelButton = new QPushButton("取消", this);

    // 设置密码输入为隐藏模式
    passwordEdit->setEchoMode(QLineEdit::Password);

    // 创建布局
    mainLayout = new QVBoxLayout(this);
    QHBoxLayout *usernameLayout = new QHBoxLayout;
    QHBoxLayout *passwordLayout = new QHBoxLayout;
    QHBoxLayout *buttonLayout = new QHBoxLayout;

    // 添加控件到布局
    usernameLayout->addWidget(usernameLabel);
    usernameLayout->addWidget(usernameEdit);
    passwordLayout->addWidget(passwordLabel);
    passwordLayout->addWidget(passwordEdit);
    buttonLayout->addWidget(loginButton);
    buttonLayout->addWidget(cancelButton);

    // 添加子布局到主布局
    mainLayout->addWidget(titleLabel, 0, Qt::AlignCenter);
    mainLayout->addLayout(usernameLayout);
    mainLayout->addLayout(passwordLayout);
    mainLayout->addLayout(buttonLayout);

    // 设置布局间距
    mainLayout->setSpacing(15);

    // 连接信号和槽
    connect(loginButton, &QPushButton::clicked, this, &Widget::onLoginButtonClicked);
    connect(cancelButton, &QPushButton::clicked, this, &Widget::onCancelButtonClicked);
}

Widget::~Widget()
{
    // 布局会自动删除其管理的控件
}

void Widget::onLoginButtonClicked()
{
    qDebug() << "登录按钮被点击";
    QString username = usernameEdit->text();
    QString password = passwordEdit->text();

    // 简单验证示例
    if (username == "admin" && password == "123456") {
        qDebug() << "登录成功";

        // 创建并显示首页窗口
        Index *indexWindow = new Index();
        indexWindow->show();

        close(); // 关闭登录窗口
    } else {
        qDebug() << "登录失败: 用户名或密码错误";
    }
}

void Widget::onCancelButtonClicked()
{
    qDebug() << "取消按钮被点击";
    usernameEdit->clear();
    passwordEdit->clear();
}
