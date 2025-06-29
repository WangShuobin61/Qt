#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QDateTime>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <opencv2/opencv.hpp>
#include <opencv2/objdetect.hpp>
#include <QLineEdit>
#include <vector>
#include <QTcpSocket>
#include <QNetworkReply>
#include <QStringConverter>

class AttendanceSystem : public QWidget
{
    Q_OBJECT

public:
    AttendanceSystem(QWidget *parent = nullptr);
    ~AttendanceSystem();

    QFrame* getCameraFrame() const { return cameraFrame; }

protected:
    void resizeEvent(QResizeEvent *event) override;
    void onFaceRegistrationClicked();
    void onPunchCardClicked();
    void processFrame();
    void sendPunchCardData(const QString &name, const QString &id, const QString &time);

private slots:
    void updateTime();
    void onCheckInClicked();
    void saveFaceData(const cv::Mat &face, const QString &name, const QString &id);
    void saveDatabase();
    void loadDatabase();

signals:
    void faceRecognized(QString name, QString id);

private:
    // UI 组件
    QLabel *nameLabel;
    QLabel *nameValueLabel;
    QLabel *idLabel;
    QLabel *idValueLabel;
    QLabel *timeLabel;
    QPushButton *checkInButton;
    QPushButton *punchCardButton;
    QFrame *cameraFrame;

    QTimer *timer;
    QLineEdit *nameLineEdit; // 新增姓名输入框
    QLineEdit *idLineEdit; // 新增工号输入框
    // 人脸检测器
    cv::CascadeClassifier faceCascade;
    // 在头文件中添加
    cv::VideoCapture camera;
    QLabel *cameraLabel;
    QTimer *frameTimer;

    int consecutiveMatchesCount = 0;  // 连续匹配计数
    QString lastMatchedId = "";       // 上一次匹配的工号

    // 保存上次绘制的信息
    struct LastDrawnInfo {
        cv::Rect faceRect;
        QString name;
        QString id;
    };
    LastDrawnInfo lastDrawnInfo;

    // 人脸数据结构
    struct FaceData {
        QString name;
        QString id; // 添加工号字段
        cv::Mat faceImage;
    };
    QVector<FaceData> faceDatabase;
    QString databaseSavePath;

    // 默认字体
    QFont defaultFont;
    // 打卡状态标志
    bool isPunching;

    void initCamera();
    void initUI();
    void updateCameraAspectRatio();
};
#endif // WIDGET_H
