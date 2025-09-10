#include "basewindow.h"
#include <QResizeEvent>
#include <QDebug>
#include <QScreen>
#include <QApplication>
#include <QTimer>

BaseWindow::BaseWindow(QWidget *parent) : QWidget(parent)
{
    // 所有窗口默认背景色
    setStyleSheet("background-color: #0f214f;");
}

BaseWindow::~BaseWindow()
{
    // 删除所有动画对象
    for (auto anim : buttonAnimations) {
        delete anim;
    }
}

void BaseWindow::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);

    // 延迟更新按钮位置，确保布局已完成
    QTimer::singleShot(50, this, [this]() {
        for (auto it = buttonAnimations.begin(); it != buttonAnimations.end(); ++it) {
            QPushButton *button = it.key();
            saveButtonGeometry(button);
        }
    });
}

void BaseWindow::setWindowSizeAndPosition(bool maximize)
{
    // 获取主屏幕信息
    QScreen *primaryScreen = QApplication::primaryScreen();
    QRect screenGeometry = primaryScreen->geometry();

    // 计算最小尺寸（屏幕短边分辨率的70%）
    int minEdge = qMin(screenGeometry.width(), screenGeometry.height()) * 0.70;
    int minWidth = static_cast<int>(minEdge * 16.0 / 9.0);
    int minHeight = minEdge;
    setMinimumSize(minWidth, minHeight);

    // 计算初始尺寸（屏幕分辨率的90%）
    int defaultEdge = qMin(screenGeometry.width(), screenGeometry.height()) * 0.9;
    int defaultWidth = static_cast<int>(defaultEdge * 16.0 / 9.0);
    int defaultHeight = defaultEdge;

    // 设置初始大小
    resize(defaultWidth, defaultHeight);

    // 窗口设置为最大化
    if (maximize) {
        setWindowState(Qt::WindowMaximized);
    }
}

QLabel* BaseWindow::createTitleLabel(const QString &text, int fontSize, int heightMultiplier)
{
    QLabel *titleLabel = new QLabel(text, this);
    titleLabel->setStyleSheet(QString("color: white; font-size: %1px; font-weight: bold;").arg(fontSize));
    titleLabel->setAlignment(Qt::AlignCenter);

    // 设置标题高度
    QFontMetrics fm(titleLabel->font());
    int fontSizePx = fm.height();
    int titleHeight = fontSizePx * heightMultiplier;
    titleLabel->setFixedHeight(titleHeight);

    return titleLabel;
}

void BaseWindow::setupButtonAnimation(QPushButton *button)
{
    // 创建动画对象
    QPropertyAnimation* anim = new QPropertyAnimation(button, "geometry", this);
    anim->setDuration(200); // 动画持续时间200ms
    anim->setEasingCurve(QEasingCurve::OutBack); // 弹性出效果

    // 保存动画对象
    buttonAnimations.insert(button, anim);

    // 安装事件过滤器
    button->installEventFilter(this);

    // 延迟保存按钮几何位置
    QTimer::singleShot(100, this, [this, button]() {
        saveButtonGeometry(button);
    });
}

void BaseWindow::saveButtonGeometry(QPushButton *button)
{
    // 确保按钮已经完成布局
    if (button->isVisible()) {
        buttonOriginalGeometries[button] = button->geometry();
    }
}

void BaseWindow::startButtonAnimation(QPushButton *button, double scale)
{
    // 确保原始几何位置已保存
    if (!buttonOriginalGeometries.contains(button)) {
        saveButtonGeometry(button);
    }

    // 如果仍然没有几何位置，直接返回
    if (!buttonOriginalGeometries.contains(button)) {
        return;
    }

    // 获取动画对象
    QPropertyAnimation *anim = buttonAnimations.value(button);
    if (!anim) return;

    // 停止当前动画并应用当前值
    if (anim->state() == QAbstractAnimation::Running) {
        anim->stop();
        // 应用动画的当前值到按钮几何位置
        button->setGeometry(anim->currentValue().toRect());
    }

    // 获取最新的原始几何位置
    QRect originalRect = buttonOriginalGeometries.value(button);

    // 使用浮点数计算避免舍入误差
    qreal centerX = originalRect.x() + originalRect.width() / 2.0;
    qreal centerY = originalRect.y() + originalRect.height() / 2.0;

    qreal newWidth = originalRect.width() * scale;
    qreal newHeight = originalRect.height() * scale;

    // 四舍五入避免偏移
    int newX = qRound(centerX - newWidth / 2.0);
    int newY = qRound(centerY - newHeight / 2.0);
    int newW = qRound(newWidth);
    int newH = qRound(newHeight);

    QRect scaledRect(newX, newY, newW, newH);

    // 避免在动画过程中几何位置发生变化
    anim->stop();

    // 设置动画参数
    anim->setStartValue(button->geometry());
    anim->setEndValue(scaledRect);

    // 开始动画
    anim->start();
}

bool BaseWindow::eventFilter(QObject *watched, QEvent *event)
{
    QPushButton *button = qobject_cast<QPushButton*>(watched);
    if (button && buttonAnimations.contains(button)) {
        if (event->type() == QEvent::Enter) {
            // 确保使用最新位置
            saveButtonGeometry(button);
            startButtonAnimation(button, 1.1);
            return true;
        } else if (event->type() == QEvent::Leave) {
            // 恢复时使用原始位置
            startButtonAnimation(button, 1.0);
            return true;
        }
    }
    return QWidget::eventFilter(watched, event);
}
