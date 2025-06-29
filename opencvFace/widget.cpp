#include "widget.h"
#include <QResizeEvent>
#include <QFont>
#include <QSpacerItem>
#include <QDebug>
#include <QDir>
#include <QStringConverter>
#include <QPainter>
#include <QMessageBox>

using namespace cv;

// 声明一个标志变量，用于指示是否在打卡状态
bool isPunching = false;

// 声明一个计数变量，用于记录录入的人脸张数
int recordedCount = 0;

AttendanceSystem::AttendanceSystem(QWidget *parent)
    : QWidget(parent)
{
    initUI();

    // 保存默认字体
    defaultFont = nameLineEdit->font();

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &AttendanceSystem::updateTime);
    timer->start(1000);

    initCamera();

    // 设置数据库保存路径
    databaseSavePath = "D:/astu/Qt/opencvFace/faces/database.txt";

    // 连接窗口关闭事件到保存数据库函数
    connect(this, &QWidget::destroyed, this, &AttendanceSystem::saveDatabase);

    // 加载数据库
    loadDatabase();

    updateTime();

    // 连接 faceRecognized 信号到槽函数
    connect(this, &AttendanceSystem::faceRecognized, this, [this](QString name, QString id) {
        if (!isPunching) return;
        if (nameLineEdit->isEnabled()) return;

        nameLineEdit->setText(name);
        idLineEdit->setText(id);
    });
}

AttendanceSystem::~AttendanceSystem()
{
}

void AttendanceSystem::initUI()
{
    // 设置窗口属性
    setWindowTitle("人脸识别考勤系统");
    resize(800, 500);

    // 主布局 - 添加外边距使内容不紧贴窗口边界
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20); // 四周留白20px
    mainLayout->setSpacing(15); // 两栏间距15px

    // 左侧信息面板
    QFrame *infoFrame = new QFrame(this);
    infoFrame->setFrameShape(QFrame::StyledPanel);
    infoFrame->setStyleSheet("QFrame { background-color: #f8f9fa; border-radius: 8px; }");
    infoFrame->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);

    QVBoxLayout *infoLayout = new QVBoxLayout(infoFrame);
    infoLayout->setContentsMargins(15, 15, 15, 15);
    infoLayout->setSpacing(10);

    // 姓名输入框
    nameLabel = new QLabel("姓名：", infoFrame);
    nameLineEdit = new QLineEdit("", infoFrame); // 创建可编辑的姓名输入框
    nameLineEdit->setFixedHeight(30);
    //nameLineEdit->setEnabled(false); // 设为不可编辑，防止用户直接修改

    // 工号输入框
    idLabel = new QLabel("工号：", infoFrame);
    idLineEdit = new QLineEdit("", infoFrame); // 创建可编辑的工号输入框
    idLineEdit->setFixedHeight(30);
    //idLineEdit->setEnabled(false); // 设为不可编辑，防止用户直接修改

    // 时间显示
    timeLabel = new QLabel("", infoFrame);
    timeLabel->setFont(QFont("Microsoft YaHei", 14, QFont::Bold));
    timeLabel->setAlignment(Qt::AlignCenter);

    // 录入人脸按钮
    checkInButton = new QPushButton("录入人脸", infoFrame);
    checkInButton->setFixedHeight(40);
    checkInButton->setStyleSheet(
        "QPushButton {"
        "   background-color: #4CAF50;" // 绿色背景
        "   color: white;"
        "   border-radius: 5px;"
        "   font: bold 12px 'Microsoft YaHei';"
        "}"
        "QPushButton:disabled {"
        "   background-color: #cccccc;" // 灰色背景，表示禁用状态
        "}"
        );
    // 打卡按钮
    punchCardButton = new QPushButton("打卡", infoFrame);
    punchCardButton->setFixedHeight(40);
    punchCardButton->setStyleSheet(
        "QPushButton {"
        "   background-color: #2196F3;" // 蓝色背景
        "   color: white;"
        "   border-radius: 5px;"
        "   font: bold 12px 'Microsoft YaHei';"
        "}"
        "QPushButton:disabled {"
        "   background-color: #cccccc;" // 灰色背景，表示禁用状态
        "}"
        );
    connect(checkInButton, &QPushButton::clicked, this, &AttendanceSystem::onFaceRegistrationClicked);
    connect(punchCardButton, &QPushButton::clicked, this, &AttendanceSystem::onPunchCardClicked);

    // 添加组件到信息面板
    infoLayout->addStretch();
    infoLayout->addWidget(nameLabel);
    infoLayout->addWidget(nameLineEdit); // 添加姓名输入框
    infoLayout->addSpacing(15);
    infoLayout->addWidget(idLabel);
    infoLayout->addWidget(idLineEdit); // 添加工号输入框
    infoLayout->addStretch();
    infoLayout->addWidget(timeLabel);
    infoLayout->addStretch();
    infoLayout->addWidget(checkInButton);
    infoLayout->addWidget(punchCardButton);
    infoLayout->addStretch();

    // 右侧摄像头区域 (占70%宽度)
    cameraFrame = new QFrame(this);
    cameraFrame->setFrameShape(QFrame::StyledPanel);
    cameraFrame->setStyleSheet("QFrame { background-color: black; border-radius: 8px; }");
    cameraFrame->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QVBoxLayout *videoLayout = new QVBoxLayout(cameraFrame);
    cameraFrame->setLayout(videoLayout);

    // 将两栏添加到主布局，设置3:7的比例
    mainLayout->addWidget(infoFrame, 3);  // 左侧占30%
    mainLayout->addWidget(cameraFrame, 7); // 右侧占70%
}

void AttendanceSystem::onFaceRegistrationClicked()
{
    QString name = nameLineEdit->text().trimmed();
    QString id = idLineEdit->text().trimmed();

    // 验证姓名和工号是否为空
    if (name.isEmpty() || id.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "请输入姓名和工号！");
        return;
    }

    // 验证是否已经存在相同的工号
    for (const auto& data : faceDatabase) {
        if (data.id == id) {
            QMessageBox::warning(this, "工号重复", "该工号已经存在，请检查后重新输入！");
            return;
        }
    }

    checkInButton->setText("录入人脸中...");
    checkInButton->setEnabled(false);

    // 禁用打卡按钮
    punchCardButton->setEnabled(false);

    // 显示提示信息
    QLabel *promptLabel = new QLabel("请面向摄像头", cameraFrame);
    promptLabel->setAlignment(Qt::AlignCenter);
    promptLabel->setStyleSheet("color: white; font-size: 16px;");
    cameraFrame->layout()->addWidget(promptLabel);

    // 3秒后开始录入
    QTimer::singleShot(3000, this, [this, promptLabel, name, id]() {
        promptLabel->deleteLater(); // 移除提示信息

        // 重置计数器
        recordedCount = 0;
        int totalNeeded = 20;
        QTimer *recordingTimer = new QTimer(this);
        recordingTimer->setInterval(200); // 每200毫秒录入一张，每秒5张

        // 创建一个固定的提示标签
        QLabel *infoLabel = new QLabel("", cameraFrame);
        infoLabel->setAlignment(Qt::AlignCenter);
        infoLabel->setStyleSheet("color: white; font-size: 16px;");
        cameraFrame->layout()->addWidget(infoLabel);

        // 定义一个槽函数用于定时器超时事件
        auto timeoutSlot = [this, totalNeeded, recordingTimer, infoLabel, name, id]() {
            // 检测人脸并保存
            cv::Mat frame;
            camera >> frame;
            if (frame.empty()) {
                qDebug() << "获取帧失败";
                return;
            }

            cv::flip(frame, frame, 1);
            cv::cvtColor(frame, frame, cv::COLOR_BGR2RGB);

            std::vector<cv::Rect> faces;
            faceCascade.detectMultiScale(frame, faces, 1.1, 5, 0 | cv::CASCADE_SCALE_IMAGE, cv::Size(30, 30));

            bool faceRecorded = false; // 标志是否成功录入人脸

            for (const auto& face : faces) {
                // 检查人脸框大小
                if (face.width < 250 || face.height < 250) {
                    // 人脸框太小，不录入
                    infoLabel->setText("请靠前一些");
                    continue;
                } else {
                    // 人脸框合适，显示录入提示
                    infoLabel->setText("人脸正在录入...");
                }

                cv::Mat faceROI = frame(face);
                saveFaceData(faceROI, name, id);
                faceRecorded = true;

                // 增加计数器并在qDebug中输出
                recordedCount++;
                qDebug() << "已录入:" << recordedCount << "张";

                // 检查是否录入够20张
                if (recordedCount >= totalNeeded) {
                    infoLabel->setText("录入完成"); // 录入完成提示

                    // 移除提示标签
                    cameraFrame->layout()->removeWidget(infoLabel);
                    infoLabel->deleteLater();

                    // 清除左侧文本框内容
                    nameLineEdit->clear();
                    idLineEdit->clear();

                    // 恢复按钮状态
                    checkInButton->setText("录入人脸");
                    checkInButton->setEnabled(true);
                    punchCardButton->setEnabled(true);
                    saveDatabase();

                    // 停止定时器
                    recordingTimer->stop();
                    recordingTimer->deleteLater();

                    return;
                }
            }

            // 如果未检测到人脸，也要更新显示
            if (!faceRecorded) {
                qDebug() << "未检测到人脸";
            }

            // 更新显示
            QImage img(frame.data, frame.cols, frame.rows, frame.step, QImage::Format_RGB888);
            cameraLabel->setPixmap(QPixmap::fromImage(img).scaled(cameraLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        };

        // 连接定时器的超时信号到槽函数
        connect(recordingTimer, &QTimer::timeout, this, timeoutSlot);

        recordingTimer->start();
    });
}

void AttendanceSystem::onPunchCardClicked()
{
    punchCardButton->setText("正在打卡...");
    punchCardButton->setEnabled(false);
    checkInButton->setEnabled(false);
    nameLineEdit->setEnabled(false);
    idLineEdit->setEnabled(false);

    // 设置文本框的字体加粗和大小
    QFont font = nameLineEdit->font();
    font.setBold(true); // 设置加粗
    font.setPointSize(14); // 设置字体大小
    nameLineEdit->setFont(font);
    idLineEdit->setFont(font);

    // 设置文本框的文本颜色为深绿色
    nameLineEdit->setStyleSheet("QLineEdit { color: darkgreen; }");
    idLineEdit->setStyleSheet("QLineEdit { color: darkgreen; }");

    // 创建返回按钮并设置样式为绿色
    QPushButton *returnButton = new QPushButton("返回", cameraFrame);
    returnButton->setFixedHeight(40); // 设置按钮高度
    returnButton->setStyleSheet(
        "QPushButton {"
        "   background-color: #4CAF50;" // 绿色背景
        "   color: white;"
        "   border-radius: 5px;"
        "   font: bold 12px 'Microsoft YaHei';"
        "}"
        );
    cameraFrame->layout()->addWidget(returnButton);

    isPunching = true;

    // 重置连续匹配计数
    consecutiveMatchesCount = 0;
    lastMatchedId = "";

    // 定义识别超时槽函数
    QTimer *recognitionTimer = new QTimer(this);
    connect(recognitionTimer, &QTimer::timeout, this, &AttendanceSystem::processFrame);
    recognitionTimer->start(100); // 每100ms处理一帧

    // 设置返回按钮的点击事件
    connect(returnButton, &QPushButton::clicked, this, [this, returnButton, recognitionTimer]() {
        // 结束打卡，恢复按钮状态
        isPunching = false;

        // 清空左侧输入框并恢复默认样式
        nameLineEdit->clear();
        idLineEdit->clear();
        nameLineEdit->setFont(defaultFont);
        idLineEdit->setFont(defaultFont);
        nameLineEdit->setStyleSheet("");
        idLineEdit->setStyleSheet("");

        // 添加延迟保证UI更新
        QTimer::singleShot(100, [=]() {
            punchCardButton->setText("打卡");
            punchCardButton->setEnabled(true);
            checkInButton->setEnabled(true);
            nameLineEdit->setEnabled(true);
            idLineEdit->setEnabled(true);
        });

        // 移除返回按钮
        cameraFrame->layout()->removeWidget(returnButton);
        returnButton->deleteLater();

        // 停止定时器
        recognitionTimer->stop();
        recognitionTimer->deleteLater();
    });
}

void AttendanceSystem::sendPunchCardData(const QString &name, const QString &id, const QString &time) {
    // 构建要发送的数据格式：RECORD:姓名:工号:时间
    QString dataToSend = QString("RECORD:%1:%2:%3").arg(name).arg(id).arg(time);

    // 发送到服务器
    QTcpSocket *socket = new QTcpSocket(this);
    connect(socket, &QTcpSocket::connected, this, [socket, dataToSend]() {
        socket->write(dataToSend.toUtf8()); // 使用 toUtf8() 转换为字节
        socket->waitForBytesWritten(3000);
        socket->disconnectFromHost();
    });

    socket->connectToHost("10.11.17.52", 4567); // 使用实际服务器 IP 和端口
}

// 修改 processFrame 函数
void AttendanceSystem::processFrame() {
    if (!isPunching) return; // 确保仅在打卡时执行

    cv::Mat frame;
    camera >> frame;
    if (frame.empty()) {
        qDebug() << "获取帧失败";
        return;
    }

    cv::flip(frame, frame, 1);
    cv::cvtColor(frame, frame, cv::COLOR_BGR2RGB);

    std::vector<cv::Rect> faces;
    faceCascade.detectMultiScale(frame, faces, 1.1, 5, 0 | cv::CASCADE_SCALE_IMAGE, cv::Size(30, 30));

    QString matchedName = "Unknown";
    QString matchedId = "Unknown";
    bool faceDetected = false;

    if (!faces.empty() && !faceDatabase.empty()) {
        cv::Mat grayFaceROI;
        cv::Mat faceROI = frame(faces[0]);
        cv::cvtColor(faceROI, grayFaceROI, cv::COLOR_BGR2GRAY);
        cv::resize(grayFaceROI, grayFaceROI, cv::Size(128, 128));

        cv::Mat currentFace = grayFaceROI.clone();
        double minDist = 1000000.0;

        for (const auto& data : faceDatabase) {
            cv::Mat grayFaceData;
            if (data.faceImage.type() != CV_8UC1) {
                cv::cvtColor(data.faceImage, grayFaceData, cv::COLOR_BGR2GRAY);
            } else {
                grayFaceData = data.faceImage.clone();
            }
            cv::resize(grayFaceData, grayFaceData, currentFace.size());
            double dist = cv::norm(grayFaceData, currentFace, cv::NORM_L2);
            if (dist < minDist) {
                minDist = dist;
                matchedName = data.name;
                matchedId = data.id;
            }
        }

        if (minDist < 3900) {
            // 更新连续匹配计数
            if (matchedId == lastMatchedId) {
                consecutiveMatchesCount++;
            } else {
                consecutiveMatchesCount = 1;
                lastMatchedId = matchedId;
            }

            // 如果连续15次匹配到同一工号，提示打卡成功
            if (consecutiveMatchesCount >= 15) {
                QMessageBox::information(this, "打卡成功", QString("%1 (%2) 打卡成功！").arg(matchedName).arg(matchedId));
                consecutiveMatchesCount = 0; // 重置计数
                lastMatchedId = "";          // 重置上次匹配的工号

                // 获取当前时间
                QString currentTime = QDateTime::currentDateTime().toString("yyyy年MM月dd日 hh:mm:ss");

                // 发送打卡数据到服务器
                sendPunchCardData(matchedName, matchedId, currentTime);

                // 清空显示
                nameLineEdit->clear();
                idLineEdit->clear();
                nameLineEdit->setFont(defaultFont);
                idLineEdit->setFont(defaultFont);
                nameLineEdit->setStyleSheet("");
                idLineEdit->setStyleSheet("");
                return;
            }

            // 使用 QPainter 显示中文文本
            QImage img(frame.data, frame.cols, frame.rows, frame.step, QImage::Format_RGB888);
            QPainter painter(&img);
            QFont font("Microsoft YaHei", 24);
            painter.setFont(font);
            painter.setPen(QColor(0, 255, 0)); // 绿色
            painter.drawText(faces[0].tl().x, faces[0].tl().y - 5, matchedName + " (" + matchedId + ")"); // 调整文本位置

            cameraLabel->setPixmap(QPixmap::fromImage(img).scaled(cameraLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
            emit faceRecognized(matchedName, matchedId);
            faceDetected = true;
        } else {
            cv::putText(frame, "Unknown", faces[0].tl(), cv::FONT_HERSHEY_SIMPLEX, 1, cv::Scalar(0, 0, 255), 2);
            // 检测到未知人脸，不重置计数
        }
    }

    // 如果检测到其他人脸，才重置计数
    if (faceDetected && matchedId != lastMatchedId) {
        consecutiveMatchesCount = 1;
        lastMatchedId = matchedId;
    }

    // 更新显示
    QImage img(frame.data, frame.cols, frame.rows, frame.step, QImage::Format_RGB888);
    cameraLabel->setPixmap(QPixmap::fromImage(img).scaled(cameraLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

void AttendanceSystem::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    updateCameraAspectRatio();
}

void AttendanceSystem::updateCameraAspectRatio()
{
    if (cameraFrame) {
        int height = cameraFrame->height();
        int idealWidth = height * 16 / 9;
        if (idealWidth < cameraFrame->width()) {
            cameraFrame->setMaximumWidth(idealWidth);
            cameraFrame->setMinimumWidth(idealWidth);
        } else {
            cameraFrame->setMaximumWidth(QWIDGETSIZE_MAX);
            cameraFrame->setMinimumWidth(0);
        }
    }
}

void AttendanceSystem::updateTime()
{
    timeLabel->setText(QDateTime::currentDateTime().toString("yyyy年MM月dd日\nhh:mm:ss"));
}

void AttendanceSystem::saveFaceData(const cv::Mat &face, const QString &name, const QString &id)
{
    QString baseDir = "D:/astu/Qt/opencvFace/faces";
    QDir dir(baseDir);
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    QString idDir = QString("%1/%2").arg(baseDir).arg(id);
    if (!QDir(idDir).exists()) {
        QDir().mkdir(idDir);
    }

    QString faceFilePath = QString("%1/%2.png").arg(idDir).arg(faceDatabase.size());
    cv::imwrite(faceFilePath.toStdString(), face);

    QString infoFilePath = QString("%1/face_info.txt").arg(baseDir);
    QFile infoFile(infoFilePath);
    if (infoFile.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&infoFile);
        out.setEncoding(QStringConverter::Utf8); // 设置编码为 UTF-8
        out << name << "," << id << "," << faceFilePath << "\n";
        infoFile.close();
    }

    FaceData data;
    data.faceImage = face.clone();
    data.name = name;
    data.id = id;
    faceDatabase.push_back(data);

    qDebug() << "人脸数据已保存：姓名：" << name << " 工号：" << id; // 调试输出
    qDebug() << "图像文件路径：" << faceFilePath;
}

void AttendanceSystem::saveDatabase()
{
    QString saveDir = "D:/astu/Qt/opencvFace/faces";
    QDir dir(saveDir);
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    QFile databaseFile(databaseSavePath);
    if (databaseFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&databaseFile);
        out.setEncoding(QStringConverter::Utf8); // 设置编码为 UTF-8
        for (const auto& data : faceDatabase) {
            out << data.name << "," << data.id << "\n";
        }
        databaseFile.close();
        qDebug() << "人脸数据库已保存到：" << databaseSavePath;
    } else {
        qDebug() << "无法打开数据库文件进行保存：" << databaseSavePath;
    }
}

void AttendanceSystem::loadDatabase()
{
    QString baseDir = "D:/astu/Qt/opencvFace/faces";
    QString faceInfoPath = QString("%1/face_info.txt").arg(baseDir);
    QFile faceInfoFile(faceInfoPath);

    qDebug() << "人脸信息文件路径：" << faceInfoPath;
    qDebug() << "人脸信息文件是否存在：" << faceInfoFile.exists();

    if (faceInfoFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&faceInfoFile);
        in.setEncoding(QStringConverter::Utf8); // 设置编码为 UTF-8
        while (!in.atEnd()) {
            QString line = in.readLine();
            QStringList parts = line.split(",");
            if (parts.size() >= 3) {
                FaceData data;
                data.name = parts[0];
                data.id = parts[1];
                QString imageFilePath = parts[2];
                data.faceImage = cv::imread(imageFilePath.toStdString(), cv::IMREAD_GRAYSCALE);
                if (!data.faceImage.empty()) {
                    faceDatabase.push_back(data);
                    qDebug() << "加载人脸数据：姓名：" << data.name << " 工号：" << data.id; // 调试输出
                } else {
                    qDebug() << "无法加载图像文件：" << imageFilePath;
                }
            }
        }
        faceInfoFile.close();
        qDebug() << "人脸数据库已加载：" << faceDatabase.size() << "条记录";
    } else {
        qDebug() << "无法打开人脸信息文件进行加载：" << faceInfoPath;
    }
}

void AttendanceSystem::initCamera()
{
    camera.open(0);

    if (!camera.isOpened()) {
        qDebug() << "无法打开摄像头，尝试备用摄像头...";
        camera.open(1);
        if (!camera.isOpened()) {
            qDebug() << "完全无法打开摄像头";
            QLabel *errorLabel = new QLabel("摄像头不可用", cameraFrame);
            errorLabel->setAlignment(Qt::AlignCenter);
            errorLabel->setStyleSheet("color: white; font-size: 16px;");
            return;
        }
    }

    QVBoxLayout *videoLayout = new QVBoxLayout(cameraFrame);
    cameraLabel = new QLabel(cameraFrame);
    cameraLabel->setAlignment(Qt::AlignCenter);
    cameraLabel->setStyleSheet("background-color: black;");
    videoLayout->addWidget(cameraLabel);

    faceCascade.load("D:/Apps/opencv/opencv-build/install/etc/haarcascades/haarcascade_frontalface_alt2.xml");

    frameTimer = new QTimer(this);
    connect(frameTimer, &QTimer::timeout, [this]() {
        cv::Mat frame;
        camera >> frame;

        if (frame.empty()) {
            qDebug() << "获取帧失败";
            return;
        }

        cv::flip(frame, frame, 1);
        cv::cvtColor(frame, frame, cv::COLOR_BGR2RGB);

        std::vector<cv::Rect> faces;
        faceCascade.detectMultiScale(frame, faces, 1.1, 5, 0 | cv::CASCADE_SCALE_IMAGE, cv::Size(30, 30));

        // 在主界面和录入人脸界面只绘制人脸方框
        for (const auto& face : faces) {
            cv::rectangle(frame, face, cv::Scalar(0, 255, 0), 2);
            // 如果处于录入状态，保存人脸数据
            if (checkInButton->text() == "正在录入...") {
                cv::Mat faceROI = frame(face);
                saveFaceData(faceROI, nameLineEdit->text(), idLineEdit->text());
            }
        }

        QImage img(frame.data, frame.cols, frame.rows, frame.step, QImage::Format_RGB888);
        cameraLabel->setPixmap(QPixmap::fromImage(img).scaled(cameraLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    });

    frameTimer->start(33);
}
