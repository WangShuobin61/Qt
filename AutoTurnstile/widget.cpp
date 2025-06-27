#include "widget.h"
#include "index.h"
#include <QDebug>
#include <QScreen>
#include <QApplication>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSizePolicy>
#include <QtGlobal>
#include <QPropertyAnimation>
#include <QEvent>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , loginAnim(nullptr)
    , cancelAnim(nullptr)
{
    // 设置窗口标题为"匝道口综合管控平台 - 登录"
    setWindowTitle("匝道口综合管控平台 - 登录");

    // 获取主屏幕信息
    QScreen *primaryScreen = QApplication::primaryScreen();
    QRect screenGeometry = primaryScreen->geometry();

    // 计算最小尺寸（屏幕短边分辨率的50%）
    int minEdge = qMin(screenGeometry.width(), screenGeometry.height()) * 0.5;
    int minWidth = static_cast<int>(minEdge * 16.0 / 9.0);
    int minHeight = minEdge;
    setMinimumSize(minWidth, minHeight);

    // 计算初始尺寸（屏幕分辨率的80%）
    int defaultEdge = qMin(screenGeometry.width(), screenGeometry.height()) * 0.8;
    int defaultWidth = static_cast<int>(defaultEdge * 16.0 / 9.0);
    int defaultHeight = defaultEdge;

    // 设置初始大小
    resize(defaultWidth, defaultHeight);

    // 窗口设置为最大化
    setWindowState(Qt::WindowMaximized);

    // 创建顶部标题标签
    QLabel *topTitleLabel = new QLabel("匝道口综合管控平台", this);
    topTitleLabel->setStyleSheet("color: white; font-size: 24px; font-weight: bold;");  // 设置白色、24px、粗体字体
    topTitleLabel->setAlignment(Qt::AlignCenter);  // 文本居中对齐

    // 创建主垂直布局，用于整体页面排列
    mainVerticalLayout = new QVBoxLayout(this);
    mainVerticalLayout->setContentsMargins(0, 30, 0, 0);  // 设置顶部边距为30px

    // 创建登录表单的垂直布局，简化布局结构
    loginFormLayout = new QVBoxLayout;
    loginFormLayout->setSpacing(15);  // 设置控件间距为15px

    // 创建欢迎标签
    titleLabel = new QLabel("欢迎登录系统", this);
    titleLabel->setStyleSheet("color: white; font-size: 18px; font-weight: bold;");  // 设置白色、18px、粗体字体
    titleLabel->setAlignment(Qt::AlignCenter);  // 文本居中对齐

    // 创建用户名输入框（增加高度）
    usernameEdit = new QLineEdit(this);
    usernameEdit->setMinimumSize(0, 40);  // 设置最小高度40px
    // 创建密码输入框（增加高度）
    passwordEdit = new QLineEdit(this);
    passwordEdit->setEchoMode(QLineEdit::Password);
    passwordEdit->setMinimumSize(0, 40);  // 设置最小高度40px

    // 设置输入框提示信息（替代传统标签）
    usernameEdit->setPlaceholderText("请输入用户名（默认 admin）");  // 用户名提示
    passwordEdit->setPlaceholderText("请输入密码（默认 123456）");  // 密码提示

    // 优化提示文本样式：设置为浅灰色(#9ca3af)、14px字体
    usernameEdit->setStyleSheet(usernameEdit->styleSheet() +
                                "QLineEdit::placeholder { color: #9ca3af; font-size: 14px; }");
    passwordEdit->setStyleSheet(passwordEdit->styleSheet() +
                                "QLineEdit::placeholder { color: #9ca3af; font-size: 14px; }");

    // 计算输入框宽度：取屏幕宽度的10%或250px中的较小值
    int screenWidth = screenGeometry.width();
    double widthRatio = screenWidth * 0.1;        // 计算屏幕宽度的10%
    int inputWidth = qMin(static_cast<int>(widthRatio), 250);  // 取较小值作为输入框宽度

    // 设置输入框尺寸：最小宽度、最大宽度和尺寸策略
    usernameEdit->setMinimumWidth(inputWidth);
    passwordEdit->setMinimumWidth(inputWidth);
    usernameEdit->setMaximumWidth(inputWidth * 1.5);  // 允许最大扩展到1.5倍宽度
    passwordEdit->setMaximumWidth(inputWidth * 1.5);
    usernameEdit->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);  // 水平方向优先，垂直方向固定
    passwordEdit->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);

    // 创建按钮布局（水平排列）
    buttonLayout = new QHBoxLayout;
    loginButton = new QPushButton("登录", this);    // 创建登录按钮
    cancelButton = new QPushButton("取消", this);  // 创建取消按钮

    // 设置按钮尺寸：宽100px，高38px
    loginButton->setMinimumSize(100, 38);
    cancelButton->setMinimumSize(100, 38);

    // 设置登录按钮样式：蓝色背景、白色文字、5px圆角、14px字体
    loginButton->setStyleSheet("QPushButton {background-color: #1e90ff; color: white; border-radius: 5px; font-size: 14px;}"
                               "QPushButton:hover {background-color: #0078d7;}");  // 悬停时颜色加深

    // 设置取消按钮样式：灰色背景、白色文字、5px圆角、14px字体
    cancelButton->setStyleSheet("QPushButton {background-color: #666666; color: white; border-radius: 5px; font-size: 14px;}"
                                "QPushButton:hover {background-color: #444444;}");  // 悬停时颜色加深

    // 将按钮添加到按钮布局，中间间隔20px
    buttonLayout->addWidget(loginButton);
    buttonLayout->addSpacing(20);
    buttonLayout->addWidget(cancelButton);

    // 将控件添加到表单布局（垂直排列）
    loginFormLayout->addWidget(titleLabel);          // 添加欢迎标签
    loginFormLayout->addWidget(usernameEdit);        // 添加用户名输入框
    loginFormLayout->addWidget(passwordEdit);        // 添加密码输入框
    loginFormLayout->addLayout(buttonLayout);        // 添加按钮布局

    // 设置表单布局在垂直方向居中
    loginFormLayout->setAlignment(Qt::AlignCenter);

    // 将顶部标题和登录表单添加到主布局
    mainVerticalLayout->addWidget(topTitleLabel);    // 添加顶部标题
    mainVerticalLayout->addStretch(1);               // 添加弹性空间（上方）
    mainVerticalLayout->addLayout(loginFormLayout);  // 添加登录表单
    mainVerticalLayout->addStretch(2);               // 添加弹性空间（下方，比例为上方的2倍）

    // 设置整个窗口的背景颜色为深蓝色(#0f214f)
    setStyleSheet("background-color: #0f214f;");

    // 连接按钮点击信号到相应的槽函数
    connect(loginButton, &QPushButton::clicked, this, &Widget::onLoginButtonClicked);
    connect(cancelButton, &QPushButton::clicked, this, &Widget::onCancelButtonClicked);

    // 设置按钮动画
    loginAnim = new QPropertyAnimation(loginButton, "scale");
    cancelAnim = new QPropertyAnimation(cancelButton, "scale");

    // 配置动画参数
    loginAnim->setDuration(150);  // 动画持续时间150ms
    cancelAnim->setDuration(150);
    loginAnim->setEasingCurve(QEasingCurve::OutBack);  // 弹性出效果
    cancelAnim->setEasingCurve(QEasingCurve::OutBack);

    // 安装事件过滤器
    loginButton->installEventFilter(this);
    cancelButton->installEventFilter(this);
}

Widget::~Widget()
{
    // 布局会自动删除其管理的控件
}

// 事件过滤器实现
bool Widget::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == loginButton || watched == cancelButton) {
        QPushButton *button = qobject_cast<QPushButton*>(watched);
        if (!button)
            return QWidget::eventFilter(watched, event);

        if (event->type() == QEvent::Enter) {
            // 鼠标进入，放大按钮
            startButtonAnimation(button, 1.08);
        } else if (event->type() == QEvent::Leave) {
            // 鼠标离开，恢复原状
            startButtonAnimation(button, 1.0);
        }
    }
    return QWidget::eventFilter(watched, event);
}

// 启动按钮动画
void Widget::startButtonAnimation(QPushButton *button, double scale)
{
    QPropertyAnimation *anim = (button == loginButton) ? loginAnim : cancelAnim;
    if (anim) {
        anim->stop();
        anim->setStartValue(button->property("scale").toDouble());
        anim->setEndValue(scale);
        anim->start();
    }
}

// 登录按钮点击事件处理函数
void Widget::onLoginButtonClicked()
{
    qDebug() << "登录按钮被点击";
    QString username = usernameEdit->text();  // 获取用户名输入
    QString password = passwordEdit->text();  // 获取密码输入

    // 简单验证示例：用户名"admin"，密码"123456"
    if (username == "admin" && password == "123456") {
        qDebug() << "登录成功";
        Index *indexWindow = new Index();     // 创建首页窗口
        indexWindow->show();                  // 显示首页窗口
        close();                              // 关闭当前登录窗口
    } else {
        qDebug() << "登录失败: 用户名或密码错误";
    }
}

// 取消按钮点击事件处理函数
void Widget::onCancelButtonClicked()
{
    qDebug() << "取消按钮被点击";
    usernameEdit->clear();  // 清空用户名输入框
    passwordEdit->clear();  // 清空密码输入框
}
