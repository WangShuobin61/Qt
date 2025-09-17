#ifndef AUDIO_BROADCASTER_H
#define AUDIO_BROADCASTER_H

#include <QObject>
#include <QUdpSocket>
#include <QTimer>
#include <QThread>
#include <windows.h>
#include <mmsystem.h>

// 定义音频缓冲区结构体
struct WaveInBuffer {
    WAVEHDR header;
    char* buffer;
};

class AudioBroadcaster : public QObject
{
    Q_OBJECT
public:
    explicit AudioBroadcaster(QObject *parent = nullptr);
    ~AudioBroadcaster();

    // 开始音频广播
    bool startBroadcasting(const QString &broadcastAddress = "255.255.255.255", quint16 port = 6650);
    
    // 停止音频广播
    void stopBroadcasting();
    
    // 检查是否正在广播
    bool isBroadcasting() const;

private slots:
    // 处理音频数据
    void processAudioData();

private:
    QUdpSocket *m_udpSocket;         // UDP套接字，用于广播
    HWAVEIN m_waveInHandle;          // Windows音频输入句柄
    bool m_isBroadcasting;           // 广播状态标记
    QString m_broadcastAddress;      // 广播地址
    quint16 m_broadcastPort;         // 广播端口
    WAVEFORMATEX m_waveFormat;       // Windows音频格式
    WaveInBuffer* m_buffers;         // 音频缓冲区数组
    int m_numBuffers;                // 缓冲区数量
    int m_broadcastCounter;          // 广播计数器，用于统计广播次数
    
    // 初始化音频格式
    void initAudioFormat();
    
    // 初始化UDP套接字
    void initUdpSocket();
    
    // 初始化音频缓冲区
    bool initWaveBuffers();
    
    // 释放音频缓冲区
    void freeWaveBuffers();
    
    // 音频采集回调函数（静态）
    static void CALLBACK waveInProc(HWAVEIN hwi, UINT uMsg, DWORD_PTR dwInstance, DWORD_PTR dwParam1, DWORD_PTR dwParam2);
};

#endif // AUDIO_BROADCASTER_H