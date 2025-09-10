#ifndef BASEWINDOW_H
#define BASEWINDOW_H



#include <QWidget>
#include <QDebug>
#include <QHeaderView>
#include <QScreen>
#include <QApplication>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSizePolicy>
#include <QtGlobal>
#include <QPropertyAnimation>
#include <QEvent>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QFrame>
#include <QHash>
#include <QTimer>
#include <QResizeEvent> // 添加 resizeEvent 所需的头文件

class BaseWindow : public QWidget
{
    Q_OBJECT

public:
    explicit BaseWindow(QWidget *parent = nullptr);
    virtual ~BaseWindow();

protected:
    // 设置窗口尺寸和位置
    void setWindowSizeAndPosition(bool maximize = true);

    // 创建标题标签
    QLabel* createTitleLabel(const QString &text, int fontSize = 24, int heightMultiplier = 2);

    // 设置按钮动画
    void setupButtonAnimation(QPushButton *button);

    // 启动按钮动画
    void startButtonAnimation(QPushButton *button, double scale);

    // 事件过滤器
    bool eventFilter(QObject *watched, QEvent *event) override;

    // 添加 resizeEvent 声明
    void resizeEvent(QResizeEvent *event) override;

    // 按钮动画映射容器
    QHash<QPushButton*, QPropertyAnimation*> buttonAnimations;

    // 按钮原始几何位置映射
    QHash<QPushButton*, QRect> buttonOriginalGeometries;

private:
    // 保存按钮几何位置
    void saveButtonGeometry(QPushButton *button);
};

#endif // BASEWINDOW_H
