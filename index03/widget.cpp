#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    setFixedSize(290, 330);

    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // 创建登录的QGroupBox
    QGroupBox *groupbox1 = new QGroupBox("登录", this);
    QVBoxLayout *layout1 = new QVBoxLayout(groupbox1);

    QHBoxLayout *accountLayout1 = new QHBoxLayout();
    QLabel *account = new QLabel("账号：", groupbox1);
    accountLineEdit = new QLineEdit(groupbox1);
    display1 = new QLabel("0/11", accountLineEdit);
    display1->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    display1->setFixedSize(40, 20);
    display1->setStyleSheet(QString::fromLocal8Bit("border:none;color: #cccccc;font: 10pt \"微软雅黑\";"));
    accountLayout1->addWidget(account);
    accountLayout1->addWidget(accountLineEdit);
    accountLayout1->addWidget(display1);

    QHBoxLayout *passwordLayout1 = new QHBoxLayout();
    QLabel *password = new QLabel("密码：", groupbox1);
    passwordLineEdit = new QLineEdit(groupbox1);
    passwordLineEdit->setEchoMode(QLineEdit::Password);
    display2 = new QLabel("0/8", passwordLineEdit);
    display2->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    display2->setFixedSize(40, 20);
    display2->setStyleSheet(QString::fromLocal8Bit("border:none;color: #cccccc;font: 10pt \"微软雅黑\";"));
    passwordShow = new QPushButton(groupbox1);
    passwordShow->setIcon(QIcon(":/image/show.png"));
    passwordShow->setStyleSheet("QPushButton { background-color: transparent; }");
    passwordLayout1->addWidget(password);
    passwordLayout1->addWidget(passwordLineEdit);
    passwordLayout1->addWidget(display2);
    passwordLayout1->addWidget(passwordShow);

    layout1->addLayout(accountLayout1);
    layout1->addLayout(passwordLayout1);

    loginButton = new QPushButton("登录", groupbox1);
    layout1->addWidget(loginButton);

    mainLayout->addWidget(groupbox1);

    // 创建信息可选项的QGroupBox
    QGroupBox *groupbox2 = new QGroupBox("选项", this);
    QHBoxLayout *layout2 = new QHBoxLayout(groupbox2);
    QCheckBox *memory = new QCheckBox("记住密码", groupbox2);
    QCheckBox *automate = new QCheckBox("自动登录", groupbox2);
    layout2->addWidget(memory);
    layout2->addWidget(automate);
    mainLayout->addWidget(groupbox2);

    // 创建注册的QGroupBox
    QGroupBox *groupbox4 = new QGroupBox("注册", this);
    QVBoxLayout *layout4 = new QVBoxLayout(groupbox4);

    QHBoxLayout *accountLayout2 = new QHBoxLayout();
    QLabel *account2 = new QLabel("账号：", groupbox4);
    accountLineEdit2 = new QLineEdit(groupbox4);
    display3 = new QLabel("0/11", accountLineEdit2);
    display3->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    display3->setFixedSize(40, 20);
    display3->setStyleSheet(QString::fromLocal8Bit("border:none;color: #cccccc;font: 10pt \"微软雅黑\";"));
    accountLayout2->addWidget(account2);
    accountLayout2->addWidget(accountLineEdit2);
    accountLayout2->addWidget(display3);

    QHBoxLayout *passwordLayout2 = new QHBoxLayout();
    QLabel *password2 = new QLabel("设置密码：", groupbox4);
    passwordLineEdit2 = new QLineEdit(groupbox4);
    passwordLineEdit2->setEchoMode(QLineEdit::Password);
    display4 = new QLabel("0/8", passwordLineEdit2);
    display4->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    display4->setFixedSize(40, 20);
    display4->setStyleSheet(QString::fromLocal8Bit("border:none;color: #cccccc;font: 10pt \"微软雅黑\";"));
    passwordShow2 = new QPushButton(groupbox4);
    passwordShow2->setIcon(QIcon(":/image/show.png"));
    passwordShow2->setStyleSheet("QPushButton { background-color: transparent; }");
    passwordLayout2->addWidget(password2);
    passwordLayout2->addWidget(passwordLineEdit2);
    passwordLayout2->addWidget(display4);
    passwordLayout2->addWidget(passwordShow2);

    QHBoxLayout *passwordLayout3 = new QHBoxLayout();
    QLabel *password3 = new QLabel("确认密码：", groupbox4);
    passwordLineEdit3 = new QLineEdit(groupbox4);
    passwordLineEdit3->setEchoMode(QLineEdit::Password);
    display5 = new QLabel("0/8", passwordLineEdit3);
    display5->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    display5->setFixedSize(40, 20);
    display5->setStyleSheet(QString::fromLocal8Bit("border:none;color: #cccccc;font: 10pt \"微软雅黑\";"));
    passwordShow3 = new QPushButton(groupbox4);
    passwordShow3->setIcon(QIcon(":/image/show.png"));
    passwordShow3->setStyleSheet("QPushButton { background-color: transparent; }");
    passwordLayout3->addWidget(password3);
    passwordLayout3->addWidget(passwordLineEdit3);
    passwordLayout3->addWidget(display5);
    passwordLayout3->addWidget(passwordShow3);

    layout4->addLayout(accountLayout2);
    layout4->addLayout(passwordLayout2);
    layout4->addLayout(passwordLayout3);

    mainLayout->addWidget(groupbox4);

    // 连接信号与槽函数
    connect(passwordShow, &QPushButton::clicked, this, &Widget::passwordShowHide);
    connect(passwordShow2, &QPushButton::clicked, this, &Widget::passwordShowHide);
    connect(passwordShow3, &QPushButton::clicked, this, &Widget::passwordShowHide);

    connect(accountLineEdit, &QLineEdit::textEdited, this, &Widget::accountTextChange);
    connect(passwordLineEdit, &QLineEdit::textEdited, this, &Widget::passwordTextChange);
    connect(accountLineEdit2, &QLineEdit::textEdited, this, &Widget::accountTextChange);
    connect(passwordLineEdit2, &QLineEdit::textEdited, this, &Widget::passwordTextChange);
    connect(passwordLineEdit3, &QLineEdit::textEdited, this, &Widget::passwordTextChange);
}

Widget::~Widget()
{
    delete ui;
}

// 密码输入框密码显示与隐藏槽函数
void Widget::passwordShowHide()
{
    QPushButton *temp = qobject_cast<QPushButton *>(sender());
    QLineEdit *temp2;
    if (temp == passwordShow)
    {
        temp2 = passwordLineEdit;
    }
    else if (temp == passwordShow2)
    {
        temp2 = passwordLineEdit2;
    }
    else if (temp == passwordShow3)
    {
        temp2 = passwordLineEdit3;
    }

    if (temp2->echoMode() == QLineEdit::Password) {
        temp2->setEchoMode(QLineEdit::Normal); // 切换为明文显示
        temp->setIcon(QIcon(":/image/hide.png"));
    }
    else {
        temp2->setEchoMode(QLineEdit::Password); // 切换回密码显示
        temp->setIcon(QIcon(":/image/show.png"));
    }
}

// 登录注册界面的账号输入框文本变化槽函数
void Widget::accountTextChange(const QString& text)
{
    // 获取文本变化的输入框的指针
    QLineEdit *temp = qobject_cast<QLineEdit *>(sender());
    QLabel *temp2;
    if (temp == accountLineEdit)
    {
        temp2 = display1;
    }
    else
    {
        temp2 = display3;
    }
    int len = text.length();
    if (len > 11)
    {
        // 将文本回退到未超过上限时的样子
        QString text1 = text;
        // 移除最后一个字符
        text1.chop(1);
        temp->setText(text1);

        QMessageBox::warning(this, "警告", "账号位数超过上限!");
    }
    else if (len == 11)
    {
        temp2->setText(QString("%1/11").arg(len));
        temp2->setStyleSheet(QString::fromLocal8Bit("color: #1afa29;font: 10pt \"微软雅黑\";"));
    }
    else
    {
        temp2->setText(QString("%1/11").arg(len));
        temp2->setStyleSheet(QString::fromLocal8Bit("color: #FF5050;font: 10pt \"微软雅黑\";"));
    }
}

// 登录注册界面的密码输入框文本变化槽函数
void Widget::passwordTextChange(const QString& text)
{
    int len = text.length();
    // 获取文本变化的输入框的指针
    QLineEdit *temp = qobject_cast<QLineEdit *>(sender());
    QLabel *temp2;
    if (temp == passwordLineEdit)
    {
        temp2 = display2;
    }
    else if (temp == passwordLineEdit2)
    {
        temp2 = display4;
    }
    else
    {
        temp2 = display5;
    }
    if (len < 8)
    {
        temp2->setText(QString("%1/8").arg(len));
        temp2->setStyleSheet(QString::fromLocal8Bit("color: #FF5050;font: 10pt \"微软雅黑\";"));
    }
    else if (len >= 8 && len <= 16)
    {
        int l = temp2->text().length();
        if (temp2->text().at(l - 1) != '6')
        {
            temp2->resize(50, 20);
        }
        temp2->setText(QString("%1/16").arg(len));
        temp2->setStyleSheet(QString::fromLocal8Bit("color: #1afa29;font: 10pt \"微软雅黑\";"));
    }
    else
    {
        // 将文本回退到未超
        //过上限时的样子
        QString text1 = text;
        // 移除最后一个字符
        text1.chop(1);
        temp->setText(text1);

        QMessageBox::warning(this, "警告", "密码位数超过上限!");
    }
}
