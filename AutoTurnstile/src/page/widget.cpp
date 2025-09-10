#include "index.h"
#include "controllog.h"
#include "widget.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGraphicsDropShadowEffect>
#include <QScreen>
#include <QApplication>
#include <QLineEdit>
#include <QDebug>
#include <QTimer>
#include <QCryptographicHash>
#include <QFile>
#include <QMessageBox>
#include <QInputDialog>
#include <QDir>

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
    // 创建主垂直布局 - 第一层
    QVBoxLayout *mainVerticalLayout = new QVBoxLayout(this);
    mainVerticalLayout->setContentsMargins(0, 0, 0, 0);
    mainVerticalLayout->setSpacing(0);

    // 第一行：固定高度70px，显示主标题
    QLabel *topTitleLabel = createTitleLabel("匝道口综合管控平台", 24, 2);
    topTitleLabel->setFixedHeight(70);
    mainVerticalLayout->addWidget(topTitleLabel);

    // 第二行：填充剩余区域
    secondRowWidget = new QWidget(this);
    mainVerticalLayout->addWidget(secondRowWidget, 1); // 1表示填充剩余空间

    // 创建第二层主水平布局 - 修改为3列布局
    QHBoxLayout *secondRowLayout = new QHBoxLayout(secondRowWidget);
    secondRowLayout->setContentsMargins(0, 0, 0, 0);
    secondRowLayout->setSpacing(0);

    // 左侧列：占25%宽度
    leftColumnWidget = new QWidget(secondRowWidget);
    leftColumnWidget->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    leftColumnWidget->setFixedWidth(secondRowWidget->width() * 0.25);
    secondRowLayout->addWidget(leftColumnWidget);

    // 中间列：占50%宽度，放置登录表单
    middleColumnWidget = new QWidget(secondRowWidget);
    middleColumnWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    secondRowLayout->addWidget(middleColumnWidget, 2); // 2表示权重，总共4部分（1+2+1），占50%

    // 右侧列：占25%宽度
    rightColumnWidget = new QWidget(secondRowWidget);
    rightColumnWidget->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    rightColumnWidget->setFixedWidth(secondRowWidget->width() * 0.25);
    secondRowLayout->addWidget(rightColumnWidget);

    // 在中间列中创建垂直布局
    loginContentLayout = new QVBoxLayout(middleColumnWidget);
    loginContentLayout->setContentsMargins(0, 0, 0, 0); // 重置边距为0，确保没有额外空白
    loginContentLayout->setSpacing(0); // 重置间距为0
    loginContentLayout->setAlignment(Qt::AlignTop); // 确保布局顶部对齐，没有额外空白
    
    // 创建一个容器widget来放置登录表单，并设置最大宽度
    QWidget *formContainer = new QWidget(middleColumnWidget);
    QVBoxLayout *formLayout = new QVBoxLayout(formContainer);
    formLayout->setContentsMargins(0, 0, 0, 0);
    formLayout->setSpacing(15);
    formLayout->setAlignment(Qt::AlignTop); // 表单内部顶部对齐
    formContainer->setMaximumWidth(450); // 增加表单的最大宽度，为按钮动画留出空间
    formContainer->setMinimumWidth(450); // 增加表单的最小宽度，为按钮动画留出空间
    formContainer->setMinimumHeight(300); // 增加表单的最小高度，为按钮动画留出空间
    
    // 创建一个弹性空间，用于实现底部75%的间距
    QWidget *bottomSpacerWidget = new QWidget(middleColumnWidget);
    bottomSpacerWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    
    // 添加表单容器到底部弹性空间之间
    loginContentLayout->addWidget(formContainer, 0, Qt::AlignCenter); // 表单居中且不参与拉伸
    loginContentLayout->addWidget(bottomSpacerWidget, 1); // 添加底部弹性空间

    // 第一行：欢迎标签
    QLabel *titleLabel = createTitleLabel("欢迎登录系统", 18, 2);
    titleLabel->setAlignment(Qt::AlignCenter);
    formLayout->addWidget(titleLabel);

    // 第二行：用户名输入框
    usernameEdit = new QLineEdit(formContainer);
    usernameEdit->setMinimumSize(220, 40);
    usernameEdit->setMaximumSize(220, 40);
    usernameEdit->setPlaceholderText("请输入用户名（默认 admin）");
    usernameEdit->setStyleSheet(
        "QLineEdit {"
        "    background-color: rgba(194, 199, 205, 150);"  // #c2c7cd半透明
        "    border: 1px solid #639099;"                 // 添加边框
        "    border-radius: 5px;"                       // 添加圆角
        "    padding: 5px;"                           // 添加内边距
        "    color: #ffffff;"                         // 输入文本颜色
        "}"
        "QLineEdit::placeholder {"                    // 提示文本样式
        "    color: #639099;"                         // 提示文本颜色
        "    font-size: 14px;"                         // 提示文本字号
        "}");
    usernameEdit->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    formLayout->addWidget(usernameEdit, 0, Qt::AlignCenter);

    // 第三行：密码输入框
    passwordEdit = new QLineEdit(formContainer);
    passwordEdit->setEchoMode(QLineEdit::Password);
    passwordEdit->setMinimumSize(220, 40);
    passwordEdit->setMaximumSize(220, 40);
    passwordEdit->setPlaceholderText("请输入密码（默认 123456）");
    passwordEdit->setStyleSheet(
        "QLineEdit {"
        "    background-color: rgba(194, 199, 205, 150);"  // #c2c7cd半透明
        "    border: 1px solid #639099;"                 // 添加边框
        "    border-radius: 5px;"                       // 添加圆角
        "    padding: 5px;"                           // 添加内边距
        "    color: #ffffff;"                         // 输入文本颜色
        "}"
        "QLineEdit::placeholder {"                    // 提示文本样式
        "    color: #639099;"                         // 提示文本颜色
        "    font-size: 14px;"                         // 提示文本字号
        "}");
    passwordEdit->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    formLayout->addWidget(passwordEdit, 0, Qt::AlignCenter);

    // 第四行：水平排列登录和取消按钮
    QHBoxLayout *buttonsLayout = new QHBoxLayout;
    buttonsLayout->setSpacing(20);
    buttonsLayout->setAlignment(Qt::AlignCenter);

    loginButton = new QPushButton("登录", formContainer);
    cancelButton = new QPushButton("取消", formContainer);
    
    loginButton->setMinimumSize(100, 38);
    cancelButton->setMinimumSize(100, 38);

    loginButton->setStyleSheet("QPushButton {"
                               "    background-color: #1e90ff;"
                               "    color: white;"
                               "    border-radius: 5px;"
                               "    font-size: 14px;"
                               "}"
                               "QPushButton:hover {"
                               "    background-color: #0078d7;"
                               "}");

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

    buttonsLayout->addWidget(loginButton);
    buttonsLayout->addWidget(cancelButton);
    formLayout->addLayout(buttonsLayout);

    // 创建一个水平布局来放置修改密码按钮，使其与登录/取消按钮区域对齐
    QHBoxLayout *changePasswordLayout = new QHBoxLayout;
    changePasswordLayout->setContentsMargins(0, 0, 0, 0);
    changePasswordLayout->setSpacing(0);
    
    // 左侧添加与登录按钮等宽的间隔
    QSpacerItem *leftSpacer = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);
    changePasswordLayout->addItem(leftSpacer);
    
    // 第五行：修改密码按钮 - 宽度与登录按钮相同
    changePasswordButton = new QPushButton("修改密码", formContainer);
    changePasswordButton->setMinimumSize(220, 38); // 登录按钮宽度(100) + 取消按钮宽度(100) + 间距(20) = 220
    changePasswordButton->setMaximumWidth(220);
    changePasswordButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    changePasswordButton->setStyleSheet("QPushButton {"
                                        "    background-color: #28a745;"
                                        "    color: white;"
                                        "    border-radius: 5px;"
                                        "    font-size: 14px;"
                                        "}"
                                        "QPushButton:hover {"
                                        "    background-color: #218838;"
                                        "}");
    //setupButtonAnimation(changePasswordButton);
    changePasswordLayout->addWidget(changePasswordButton);
    
    // 右侧添加与左侧相同的间隔
    QSpacerItem *rightSpacer = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);
    changePasswordLayout->addItem(rightSpacer);
    
    formLayout->addLayout(changePasswordLayout);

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

    QGraphicsDropShadowEffect* changePasswordEffect = new QGraphicsDropShadowEffect(this);
    changePasswordEffect->setColor(Qt::darkGreen);
    changePasswordEffect->setBlurRadius(10);
    changePasswordEffect->setOffset(0);
    changePasswordButton->setGraphicsEffect(changePasswordEffect);

    // 连接按钮点击信号到相应的槽函数
    connect(loginButton, &QPushButton::clicked, this, &Widget::onLoginButtonClicked);
    connect(cancelButton, &QPushButton::clicked, this, &Widget::onCancelButtonClicked);
    connect(changePasswordButton, &QPushButton::clicked, this, &Widget::onChangePasswordClicked);
    
    // 安装事件过滤器以监听窗口大小变化
    installEventFilter(this);
    
    // 初始化时更新一次布局边距
    QTimer::singleShot(0, this, &Widget::updateLayoutMargins);
}

// 对密码进行哈希处理
QString Widget::hashPassword(const QString &password)
{
    QByteArray hash = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256);
    return hash.toHex();
}

// 从文件中读取密码哈希
QString Widget::getPasswordHash()
{
    // 确保db文件夹存在
    QDir dbDir("db");
    if (!dbDir.exists()) {
        dbDir.mkpath(".");
    }

    QString filePath = "db/pw.txt";
    QFile file(filePath);
    
    // 如果文件不存在，返回默认密码"123456"的哈希值
    if (!file.exists()) {
        return hashPassword("123456");
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "无法打开密码文件:" << file.errorString();
        return hashPassword("123456");
    }

    QTextStream in(&file);
    QString hash = in.readLine();
    file.close();

    // 如果文件内容为空，返回默认密码哈希值
    if (hash.isEmpty()) {
        return hashPassword("123456");
    }

    return hash;
}

// 保存密码哈希到文件
bool Widget::savePasswordHash(const QString &hash)
{
    // 确保db文件夹存在
    QDir dbDir("db");
    if (!dbDir.exists()) {
        if (!dbDir.mkpath(".")) {
            qWarning() << "无法创建db文件夹";
            return false;
        }
    }

    QString filePath = "db/pw.txt";
    QFile file(filePath);
    
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "无法打开密码文件进行写入:" << file.errorString();
        return false;
    }

    QTextStream out(&file);
    out << hash;
    file.close();

    return true;
}

// 修改密码功能
void Widget::onChangePasswordClicked()
{
    QString username = usernameEdit->text();
    QString currentPassword = passwordEdit->text();

    // 验证当前用户名和密码
    if (username != "admin") {
        QMessageBox msgBox(QMessageBox::Warning, "修改密码失败", "只有admin用户才能修改密码", QMessageBox::Ok, this);
        msgBox.setStyleSheet("QLabel { color: white; } QPushButton { color: white; background-color: #666666; border-radius: 3px; }");
        msgBox.exec();
        return;
    }

    // 获取当前密码哈希
    QString currentHash = getPasswordHash();
    
    // 验证当前密码
    if (hashPassword(currentPassword) != currentHash) {
        QMessageBox msgBox(QMessageBox::Warning, "修改密码失败", "当前密码不正确", QMessageBox::Ok, this);
        msgBox.setStyleSheet("QLabel { color: white; } QPushButton { color: white; background-color: #666666; border-radius: 3px; }");
        msgBox.exec();
        return;
    }

    // 使用自定义对话框替代QInputDialog来避免窗口大小警告
    QDialog passwordDialog(this);
    passwordDialog.setWindowTitle("修改密码");
    passwordDialog.setStyleSheet("background-color: #0f214f; color: white;");
    passwordDialog.setFixedSize(300, 200);
    
    QVBoxLayout *dialogLayout = new QVBoxLayout(&passwordDialog);
    dialogLayout->setContentsMargins(20, 20, 20, 20);
    dialogLayout->setSpacing(15);
    
    QLabel *newPasswordLabel = new QLabel("请输入新密码", &passwordDialog);
    newPasswordLabel->setStyleSheet("color: white;");
    
    QLineEdit *newPasswordEdit = new QLineEdit(&passwordDialog);
    newPasswordEdit->setEchoMode(QLineEdit::Password);
    newPasswordEdit->setStyleSheet(
        "QLineEdit {"
        "    background-color: rgba(194, 199, 205, 150);"  
        "    border: 1px solid #639099;"
        "    border-radius: 5px;"
        "    padding: 5px;"
        "    color: white;"
        "}");
    
    QLabel *confirmPasswordLabel = new QLabel("请再次输入确认新密码", &passwordDialog);
    confirmPasswordLabel->setStyleSheet("color: white;");
    
    QLineEdit *confirmPasswordEdit = new QLineEdit(&passwordDialog);
    confirmPasswordEdit->setEchoMode(QLineEdit::Password);
    confirmPasswordEdit->setStyleSheet(
        "QLineEdit {"
        "    background-color: rgba(194, 199, 205, 150);"  
        "    border: 1px solid #639099;"
        "    border-radius: 5px;"
        "    padding: 5px;"
        "    color: white;"
        "}");
    
    QHBoxLayout *buttonsLayout = new QHBoxLayout;
    buttonsLayout->setSpacing(10);
    
    QPushButton *okButton = new QPushButton("确定", &passwordDialog);
    okButton->setStyleSheet("QPushButton { color: white; background-color: #666666; border-radius: 3px; } QPushButton:hover { background-color: #444444; }");
    okButton->setMinimumHeight(30);
    
    QPushButton *cancelButton = new QPushButton("取消", &passwordDialog);
    cancelButton->setStyleSheet("QPushButton { color: white; background-color: #666666; border-radius: 3px; } QPushButton:hover { background-color: #444444; }");
    cancelButton->setMinimumHeight(30);
    
    buttonsLayout->addWidget(okButton);
    buttonsLayout->addWidget(cancelButton);
    
    dialogLayout->addWidget(newPasswordLabel);
    dialogLayout->addWidget(newPasswordEdit);
    dialogLayout->addWidget(confirmPasswordLabel);
    dialogLayout->addWidget(confirmPasswordEdit);
    dialogLayout->addLayout(buttonsLayout);
    
    connect(okButton, &QPushButton::clicked, &passwordDialog, &QDialog::accept);
    connect(cancelButton, &QPushButton::clicked, &passwordDialog, &QDialog::reject);
    
    if (passwordDialog.exec() != QDialog::Accepted) {
        return; // 用户取消
    }
    
    QString newPassword = newPasswordEdit->text();
    QString confirmPassword = confirmPasswordEdit->text();
    
    // 检查新密码是否为空
    if (newPassword.isEmpty()) {
        QMessageBox msgBox(QMessageBox::Warning, "修改密码失败", "新密码不能为空", QMessageBox::Ok, this);
        msgBox.setStyleSheet("QLabel { color: white; } QPushButton { color: white; background-color: #666666; border-radius: 3px; }");
        msgBox.exec();
        return;
    }

    // 检查两次输入的新密码是否一致
    if (newPassword != confirmPassword) {
        QMessageBox msgBox(QMessageBox::Warning, "修改密码失败", "两次输入的新密码不一致", QMessageBox::Ok, this);
        msgBox.setStyleSheet("QLabel { color: white; } QPushButton { color: white; background-color: #666666; border-radius: 3px; }");
        msgBox.exec();
        return;
    }

    // 保存新密码哈希
    if (savePasswordHash(hashPassword(newPassword))) {
        QMessageBox msgBox(QMessageBox::Information, "修改密码成功", "密码已成功修改，请使用新密码登录", QMessageBox::Ok, this);
        msgBox.setStyleSheet("QLabel { color: white; } QPushButton { color: white; background-color: #666666; border-radius: 3px; }");
        msgBox.exec();
        passwordEdit->clear();
        ControlLog::writeLog("[admin]", "密码修改成功", 2);
    } else {
        QMessageBox msgBox(QMessageBox::Critical, "修改密码失败", "无法保存新密码，请检查权限", QMessageBox::Ok, this);
        msgBox.setStyleSheet("QLabel { color: white; } QPushButton { color: white; background-color: #666666; border-radius: 3px; }");
        msgBox.exec();
        ControlLog::writeLog("system", "用户尝试修改密码失败: 无法保存新密码", 2);
    }
}

void Widget::onLoginButtonClicked()
{
    qDebug() << "登录按钮被点击";
    QString username = usernameEdit->text();
    QString password = passwordEdit->text();

    // 获取存储的密码哈希
    QString storedHash = getPasswordHash();
    
    // 验证用户名和密码哈希
    if (username == "admin" && hashPassword(password) == storedHash) {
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

// 在Widget类中添加resizeEvent重写
bool Widget::eventFilter(QObject *watched, QEvent *event)
{
    // 先调用父类的eventFilter
    bool result = BaseWindow::eventFilter(watched, event);
    
    // 处理调整大小事件，用于动态更新边距
    if (event->type() == QEvent::Resize && watched == this) {
        updateLayoutMargins();
    }
    
    return result;
}

// 添加更新布局边距的方法
void Widget::updateLayoutMargins()
{
    if (secondRowWidget && leftColumnWidget && rightColumnWidget) {
        // 计算左右列的宽度（25%）
        int sideColumnWidth = secondRowWidget->width() * 0.25;
        
        // 更新左右列的宽度
        leftColumnWidget->setFixedWidth(sideColumnWidth);
        rightColumnWidget->setFixedWidth(sideColumnWidth);
    }
    
    if (loginContentLayout) {
        // 计算上边距为上级容器高度的25%
        QWidget* parentWidget = loginContentLayout->parentWidget();
        if (parentWidget) {
            int topMargin = parentWidget->height() * 0.25;
            
            // 更新内容布局的上边距
            QMargins margins = loginContentLayout->contentsMargins();
            loginContentLayout->setContentsMargins(
                margins.left(),  // 保持左margin不变
                topMargin,       // 上margin 25%
                margins.right(), // 保持右margin不变
                margins.bottom() // 保持下margin不变
            );
        }
    }
}