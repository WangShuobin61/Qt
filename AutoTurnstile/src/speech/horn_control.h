#ifndef HORNCONTROL_H
#define HORNCONTROL_H

#include <QObject>
#include <QWidget>
#include <QGridLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QGroupBox>
#include <QDebug>
#include <QMap>
#include "audio_broadcaster.h"

// 前向声明
class Index;
class turnstile;

class HornControl : public QObject
{
    Q_OBJECT
public:
    explicit HornControl(Index *parent = nullptr);
    ~HornControl();

    // 创建UI界面的函数，只接收容器指针
    void ui(QGroupBox *deviceControlContainer);
    
    // 关闭悬浮窗口的函数
    void closeFloatingWindow();

private:
    QGroupBox *m_floatingWindow; // 悬浮窗口（语音控制容器）
    QGridLayout *m_gridLayout; // 网格布局
    QLineEdit *m_textInput;    // 文本输入框
    Index *m_parentIndex;      // 指向Index的指针，用于获取选中设备
    AudioBroadcaster *m_audioBroadcaster; // 音频广播器
    
    // 按钮点击槽函数
    void onOpenHornClicked();
    void onCloseHornClicked();
    void onStartIntercomClicked();
    void onStopIntercomClicked();
    void onLoopPlayClicked();
    void onStopLoopClicked();
    void onBackClicked();

signals:

};

#endif // HORNCONTROL_H