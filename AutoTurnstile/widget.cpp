#include "index.h"
#include "turnstile.h"
#include "controllog.h"
#include "widget.h"
// // #include "HCNetSDK.h"
// #include <plaympeg4.h>
// #include <DecodeCardSdk.h>
// #include <datatype.h>
#include <QPushButton>
// #include "mvcamera.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGraphicsDropShadowEffect>
#include <QScreen>
#include <QApplication>
#include <QLineEdit>
#include <QDebug>
#include <QTimer>

Widget::Widget(QWidget *parent) : BaseWindow(parent)
{
    setWindowTitle("匝道口综合管控平台 - 登录");
    setWindowSizeAndPosition();
    setupUI();
}

Widget::~Widget()
{
    // 基类会处理动画对象的删除
}

void Widget::setupUI()
{
    // 创建顶部标题标签
    QLabel *topTitleLabel = createTitleLabel("匝道口综合管控平台", 24, 2);

    // 创建主垂直布局
    QVBoxLayout *mainVerticalLayout = new QVBoxLayout(this);
    mainVerticalLayout->setContentsMargins(0, 30, 0, 0);

    // 创建登录表单布局
    QVBoxLayout *loginFormLayout = new QVBoxLayout;
    loginFormLayout->setSpacing(15);

    // 创建欢迎标签
    QLabel *titleLabel = createTitleLabel("欢迎登录系统", 18, 1);
    titleLabel->setAlignment(Qt::AlignCenter);

    // 创建用户名输入框
    usernameEdit = new QLineEdit(this);
    usernameEdit->setMinimumSize(0, 40);
    // 创建密码输入框
    passwordEdit = new QLineEdit(this);
    passwordEdit->setEchoMode(QLineEdit::Password);
    passwordEdit->setMinimumSize(0, 40);

    // 设置输入框提示信息
    usernameEdit->setPlaceholderText("请输入用户名（默认 admin）");
    passwordEdit->setPlaceholderText("请输入密码（默认 123456）");

    // 优化提示文本样式
    usernameEdit->setStyleSheet(usernameEdit->styleSheet() +
                                "QLineEdit::placeholder { color: #9ca3af; font-size: 14px; }");
    passwordEdit->setStyleSheet(passwordEdit->styleSheet() +
                                "QLineEdit::placeholder { color: #9ca3af; font-size: 14px; }");

    // 计算输入框宽度
    QScreen *primaryScreen = QApplication::primaryScreen();
    QRect screenGeometry = primaryScreen->geometry();
    int screenWidth = screenGeometry.width();
    double widthRatio = screenWidth * 0.1;
    int inputWidth = qMin(static_cast<int>(widthRatio), 250);

    // 设置输入框尺寸
    usernameEdit->setMinimumWidth(inputWidth);
    passwordEdit->setMinimumWidth(inputWidth);
    usernameEdit->setMaximumWidth(inputWidth * 1.5);
    passwordEdit->setMaximumWidth(inputWidth * 1.5);
    usernameEdit->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    passwordEdit->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);

    // 创建按钮布局
    QHBoxLayout *buttonLayout = new QHBoxLayout;
    loginButton = new QPushButton("登录", this);
    cancelButton = new QPushButton("取消", this);

    // 设置按钮尺寸
    loginButton->setMinimumSize(100, 38);
    cancelButton->setMinimumSize(100, 38);

    // 设置登录按钮样式
    loginButton->setStyleSheet("QPushButton {"
                               "    background-color: #1e90ff;"
                               "    color: white;"
                               "    border-radius: 5px;"
                               "    font-size: 14px;"
                               "}"
                               "QPushButton:hover {"
                               "    background-color: #0078d7;"
                               "}");

    // 设置取消按钮样式
    cancelButton->setStyleSheet("QPushButton {"
                                "    background-color: #666666;"
                                "    color: white;"
                                "    border-radius: 5px;"
                                "    font-size: 14px;"
                                "}"
                                "QPushButton:hover {"
                                "    background-color: #444444;"
                                "}");

    // 为按钮添加动画
    setupButtonAnimation(loginButton);
    setupButtonAnimation(cancelButton);

    // 将按钮添加到按钮布局
    buttonLayout->addWidget(loginButton);
    buttonLayout->addSpacing(20);
    buttonLayout->addWidget(cancelButton);

    // 将控件添加到表单布局
    loginFormLayout->addWidget(titleLabel);
    loginFormLayout->addWidget(usernameEdit);
    loginFormLayout->addWidget(passwordEdit);
    loginFormLayout->addLayout(buttonLayout);

    // 设置表单布局在垂直方向居中
    loginFormLayout->setAlignment(Qt::AlignCenter);

    // 将顶部标题和登录表单添加到主布局
    mainVerticalLayout->addWidget(topTitleLabel);
    mainVerticalLayout->addStretch(1);
    mainVerticalLayout->addLayout(loginFormLayout);
    mainVerticalLayout->addStretch(2);

    // 连接按钮点击信号到相应的槽函数
    connect(loginButton, &QPushButton::clicked, this, &Widget::onLoginButtonClicked);
    connect(cancelButton, &QPushButton::clicked, this, &Widget::onCancelButtonClicked);

    // 使用QGraphicsEffect实现阴影效果
    QGraphicsDropShadowEffect* loginEffect = new QGraphicsDropShadowEffect(this);
    loginEffect->setColor(Qt::darkBlue);
    loginEffect->setBlurRadius(10);
    loginEffect->setOffset(0);
    loginButton->setGraphicsEffect(loginEffect);

    QGraphicsDropShadowEffect* cancelEffect = new QGraphicsDropShadowEffect(this);
    cancelEffect->setColor(Qt::darkGray);
    cancelEffect->setBlurRadius(10);
    cancelEffect->setOffset(0);
    cancelButton->setGraphicsEffect(cancelEffect);
}

void Widget::onLoginButtonClicked()
{
    qDebug() << "登录按钮被点击";
    QString username = usernameEdit->text();
    QString password = passwordEdit->text();

    // 简单验证示例
    if (username == "admin" && password == "123456") {
        qDebug() << "登录成功";
        ControlLog::writeLog("[admin]", "密码登录成功", 0);
        ControlLog::trimLog(1000);
        Index *indexWindow = new Index();
        indexWindow->show();
        close();
    } else {
        qDebug() << "登录失败: 用户名或密码错误";
        ControlLog::writeLog("system", "用户尝试登录失败: 用户名或密码错误", 2);
        // 添加登录失败的视觉反馈（抖动动画）
        QPropertyAnimation *shakeAnim = new QPropertyAnimation(loginButton, "pos", this);
        shakeAnim->setDuration(100);
        shakeAnim->setLoopCount(3);

        QPoint originalPos = loginButton->pos();
        shakeAnim->setKeyValueAt(0, originalPos);
        shakeAnim->setKeyValueAt(0.25, QPoint(originalPos.x() + 5, originalPos.y()));
        shakeAnim->setKeyValueAt(0.75,
                                 QPoint(originalPos.x() - 5, originalPos.y()));
        shakeAnim->setKeyValueAt(1, originalPos);

        shakeAnim->start(QAbstractAnimation::DeleteWhenStopped);
    }
}

void Widget::onCancelButtonClicked()
{
    qDebug() << "取消按钮被点击";
    // bool ret = HASCamera::GetInstance()->login("192.168.1.65", 8000,"admin", "BJjywz12.3");
    // if (ret) { qDebug() << "摄像头登录成功";} else {qDebug() << "摄像头登录失败";  }
    usernameEdit->clear();
    passwordEdit->clear();
}
