#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    setWindowTitle("你好，请登录");
    setFixedSize(800,600);
    QIcon ic(QString(":/new/prefix1/imgs/shi.png"));
    setWindowIcon(ic);

    QLabel *avatarLabel = new QLabel(this);
    avatarLabel->setGeometry(350, 100, 100, 100); // 设置位置和尺寸
    avatarLabel->setAlignment(Qt::AlignCenter);

    // 加载图片并设置样式表
    QPixmap pix(":/new/prefix1/imgs/logo.png");
    avatarLabel->setPixmap(pix.scaled(80, 80, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    avatarLabel->setStyleSheet(
        "QLabel {"
        "    border-radius: 50px;"  // 半径=宽度/2
        "    border: 2px solid #007BFF;" // 边框颜色与按钮统一
        "    background-clip: content;" // 防止背景溢出
        "}"
        );


    btn1 = new QPushButton("注册", this);
    btn2 = new QPushButton("登录", this);

    btn1->move(200,100);
    btn2->move(20,100);

    // 在Widget类的构造函数中添加如下代码（建议加在样式表设置之后）
    QCheckBox *checkRemember = new QCheckBox("记住密码", this);
    QCheckBox *checkAutoLogin = new QCheckBox("自动登录", this);

    // 设置位置（根据现有UI布局调整坐标）
    checkRemember->move(110, 80);  // 在密码输入框下方
    checkAutoLogin->move(250, 80);

    // 设置初始状态（可选）
    checkRemember->setChecked(true); // 默认记住密码
    checkAutoLogin->setChecked(false);

    // 设置工具提示（可选）
    checkRemember->setToolTip("下次自动填充账号密码");
    checkAutoLogin->setToolTip("登录成功后自动跳转");

    // 连接信号与槽（在构造函数中新增连接）
    //connect(checkRemember, &QCheckBox::stateChanged, this, &Widget::onRememberChanged);
    //connect(checkAutoLogin, &QCheckBox::stateChanged, this, &Widget::onAutoLoginChanged);

    // 设置样式（与现有按钮风格统一）
    const QString checkBoxStyle =
        "QCheckBox {"
        "    color: #444;"
        "    font-size: 14px;"
        "    spacing: 5px;"
        "}"
        "QCheckBox::indicator {"
        "    width: 16px;"
        "    height: 16px;"
        "}"
        "QCheckBox::indicator:checked {"
        "    background-color: #007BFF;"
        "    border: 1px solid #0056b3;"
        "}";

    checkRemember->setStyleSheet(checkBoxStyle);
    checkAutoLogin->setStyleSheet(checkBoxStyle);

    //QFont font;
    //font.setPixelSize(24);
    //font.setBold(true);//加粗

    lineEdit1 = new QLineEdit(this);
    lineEdit1->move(110,46);
    //lineEdit1->setFont(font);
    lineEdit2 = new QLineEdit(this);
    lineEdit2->move(110,12);
    lineEdit2->setEchoMode(QLineEdit::Password);
    //lineEdit2->setFont(font);


    //信号与槽
    // connect(btn,&QPushButton::clicked,this,&Widget::onPushButton);
    // connect(this, &Widget::testSignal, this, &Widget::testSlote);


    // 定义基础样式表常量
    const QString baseButtonStyleSheet =
        "QPushButton {"
        "    border: none; "
        "    border-radius: 5px; "
        "    padding: 10px 20px; "
        "    font-size: 16px; "
        "}"
        "QPushButton:hover {"
        "    box-shadow: 0 0 5px rgba(0, 0, 0, 0.3); "
        "}"
        "QPushButton:pressed {"
        "    color: #ccc; "
        "}"
        ;

    // 定义蓝色按钮样式表
    const QString blueButtonStyleSheet = baseButtonStyleSheet +
                                         "QPushButton {"
                                         "    background-color: #007BFF; "
                                         "    color: white; "
                                         "}"
                                         "QPushButton:hover {"
                                         "    background-color: #0056b3; "
                                         "}"
                                         "QPushButton:pressed {"
                                         "    background-color: #003d80; "
                                         "}"
        ;

    // 定义绿色按钮样式表
    const QString greenButtonStyleSheet = baseButtonStyleSheet +
                                          "QPushButton {"
                                          "    background-color: #28a745; "
                                          "    color: white; "
                                          "}"
                                          "QPushButton:hover {"
                                          "    background-color: #218838; "
                                          "}"
                                          "QPushButton:pressed {"
                                          "    background-color: #1e7e34; "
                                          "}"
        ;

    // 为按钮设置样式
    btn1->setStyleSheet(blueButtonStyleSheet);
    btn2->setStyleSheet(greenButtonStyleSheet);
}

Widget::~Widget()
{
    delete ui;

}
