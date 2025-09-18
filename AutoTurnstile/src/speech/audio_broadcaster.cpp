#include "audio_broadcaster.h"
#include <QDebug>
#include <QDateTime>
#include <QNetworkInterface>
#include <QApplication>
#include <QCoreApplication>
#include <QThread>

AudioBroadcaster::AudioBroadcaster(QObject *parent) : QObject(parent)
{
    m_udpSocket = nullptr;
    m_waveInHandle = nullptr;
    m_isBroadcasting = false;
    m_broadcastCounter = 0;
    m_broadcastPort = 6650;
    m_broadcastAddress = "255.255.255.255";
    m_buffers = nullptr;
    m_numBuffers = 2;  // 增加缓冲区数量为4
    m_broadcastCounter = 0;
    
    // 初始化音频格式
    initAudioFormat();
    
    // 初始化UDP套接字
    initUdpSocket();
}

AudioBroadcaster::~AudioBroadcaster()
{
    stopBroadcasting();
    
    if (m_udpSocket) {
        m_udpSocket->close();
        delete m_udpSocket;
        m_udpSocket = nullptr;
    }
}

void AudioBroadcaster::initAudioFormat()
{
    // 设置Windows音频格式
    m_waveFormat.wFormatTag = WAVE_FORMAT_PCM;
    m_waveFormat.nChannels = 1;           // 单声道
    m_waveFormat.nSamplesPerSec = 44100;  // 采样率
    m_waveFormat.wBitsPerSample = 16;     // 采样大小
    m_waveFormat.nBlockAlign = m_waveFormat.nChannels * m_waveFormat.wBitsPerSample / 8;    // 块对齐
    m_waveFormat.nAvgBytesPerSec = m_waveFormat.nSamplesPerSec * m_waveFormat.nBlockAlign;  // 平均字节率
    m_waveFormat.cbSize = 0;              // 扩展大小，一般为0
}

void AudioBroadcaster::initUdpSocket()
{
    if (m_udpSocket) {
        m_udpSocket->close();
        delete m_udpSocket;
    }
    
    m_udpSocket = new QUdpSocket(this);
    
    // 启用广播功能
    m_udpSocket->setSocketOption(QAbstractSocket::MulticastTtlOption, 1);
    
    // 在Qt 6中，UDP广播不需要特殊选项，直接使用即可
    // 检查套接字是否有效
    if (!m_udpSocket->isValid()) {
        qWarning() << "无法启用UDP广播";
    }
}

bool AudioBroadcaster::initWaveBuffers()
{
    // 释放已有的缓冲区
    freeWaveBuffers();
    
    // 计算每个缓冲区的大小（20ms的数据）25 3200没声音 50 1764很卡  1-60较好
    int bufferSize = m_waveFormat.nAvgBytesPerSec / 60;
    
    // 创建缓冲区数组
    m_buffers = new WaveInBuffer[m_numBuffers];
    if (!m_buffers) {
        qWarning() << "Failed to allocate memory for wave buffers";
        return false;
    }
    
    // 初始化每个缓冲区
    for (int i = 0; i < m_numBuffers; ++i) {
        m_buffers[i].buffer = new char[bufferSize];
        if (!m_buffers[i].buffer) {
            qWarning() << "Failed to allocate memory for buffer" << i;
            freeWaveBuffers();
            return false;
        }
        
        // 设置WAVEHDR结构
        ZeroMemory(&m_buffers[i].header, sizeof(WAVEHDR));
        m_buffers[i].header.lpData = m_buffers[i].buffer;
        m_buffers[i].header.dwBufferLength = bufferSize;
        m_buffers[i].header.dwFlags = 0;
        
        // 准备缓冲区
        if (waveInPrepareHeader(m_waveInHandle, &m_buffers[i].header, sizeof(WAVEHDR)) != MMSYSERR_NOERROR) {
            qWarning() << "Failed to prepare wave header" << i;
            freeWaveBuffers();
            return false;
        }
        
        // 添加缓冲区到音频输入队列
        if (waveInAddBuffer(m_waveInHandle, &m_buffers[i].header, sizeof(WAVEHDR)) != MMSYSERR_NOERROR) {
            qWarning() << "Failed to add wave buffer" << i;
            freeWaveBuffers();
            return false;
        }
    }
    
    return true;
}

void AudioBroadcaster::freeWaveBuffers()
{
    if (m_buffers) {
        // 停止并清空队列
        if (m_waveInHandle) {
            waveInReset(m_waveInHandle);
        }
        
        // 释放每个缓冲区
        for (int i = 0; i < m_numBuffers; ++i) {
            if (m_buffers[i].header.lpData) {
                waveInUnprepareHeader(m_waveInHandle, &m_buffers[i].header, sizeof(WAVEHDR));
                delete[] m_buffers[i].buffer;
                m_buffers[i].buffer = nullptr;
            }
        }
        
        delete[] m_buffers;
        m_buffers = nullptr;
    }
}

bool AudioBroadcaster::startBroadcasting(const QString &broadcastAddress, quint16 port)
{
    if (m_isBroadcasting) {
        qDebug() << "Already broadcasting audio";
        return true;
    }
    
    // 更新广播地址和端口
    m_broadcastAddress = broadcastAddress;
    m_broadcastPort = port;
    
    // 打开默认音频输入设备
    if (waveInOpen(&m_waveInHandle, WAVE_MAPPER, &m_waveFormat, 
                   (DWORD_PTR)waveInProc, (DWORD_PTR)this, CALLBACK_FUNCTION) != MMSYSERR_NOERROR) {
        qWarning() << "Failed to open wave input device";
        return false;
    }
    
    // 初始化音频缓冲区
    if (!initWaveBuffers()) {
        waveInClose(m_waveInHandle);
        m_waveInHandle = nullptr;
        return false;
    }
    
    // 开始录音
    if (waveInStart(m_waveInHandle) != MMSYSERR_NOERROR) {
        qWarning() << "Failed to start wave input";
        freeWaveBuffers();
        waveInClose(m_waveInHandle);
        m_waveInHandle = nullptr;
        return false;
    }
    
    m_isBroadcasting = true;
    qDebug() << "Started audio broadcasting to" << m_broadcastAddress << ":" << m_broadcastPort;
    return true;
}

void AudioBroadcaster::stopBroadcasting()
{
    if (!m_isBroadcasting) {
        return;
    }
    
    // 首先标记为非广播状态，防止回调函数继续发送数据
    m_isBroadcasting = false;
    m_broadcastCounter = 0;
    
    // 停止录音
    if (m_waveInHandle) {
        // 停止音频输入，但不立即重置或关闭
        waveInStop(m_waveInHandle);
        
        // 等待短暂时间，让回调函数有机会处理完当前数据
        QThread::msleep(50);
        
        // 重置音频输入设备
        waveInReset(m_waveInHandle);
        
        // 释放缓冲区
        freeWaveBuffers();
        
        // 关闭音频输入设备
        waveInClose(m_waveInHandle);
        m_waveInHandle = nullptr;
    }
    
    qDebug() << "Stopped audio broadcasting";
}

bool AudioBroadcaster::isBroadcasting() const
{
    return m_isBroadcasting;
}

void AudioBroadcaster::processAudioData()
{
    // 这个函数在主线程中执行，用于处理音频数据
}

// 音频输入回调函数
void CALLBACK AudioBroadcaster::waveInProc(HWAVEIN hwi, UINT uMsg, DWORD_PTR dwInstance, DWORD_PTR dwParam1, DWORD_PTR dwParam2)
{
    AudioBroadcaster* broadcaster = reinterpret_cast<AudioBroadcaster*>(dwInstance);
    
    switch (uMsg) {
    case WIM_DATA: {
        // 音频数据准备好了
        WAVEHDR* header = reinterpret_cast<WAVEHDR*>(dwParam1);
        
        if (broadcaster && broadcaster->m_isBroadcasting && broadcaster->m_udpSocket && hwi) {
            // 创建音频数据的副本，因为回调函数在另一个线程中执行
            QByteArray audioData(header->lpData, header->dwBytesRecorded);
            
            // 确保数据大小合理，避免发送过大的数据包
            const int MAX_UDP_PACKET_SIZE = 5000; // 设置一个合理的最大UDP包大小
            if (audioData.size() <= MAX_UDP_PACKET_SIZE) {
                // 发送UDP广播
                qint64 bytesWritten = broadcaster->m_udpSocket->writeDatagram(
                    audioData, 
                    QHostAddress(broadcaster->m_broadcastAddress), 
                    broadcaster->m_broadcastPort
                );
                
                if (bytesWritten == -1) {
                    qWarning() << "Failed to send UDP datagram:" << broadcaster->m_udpSocket->errorString();
                } else {
                    // 增加广播计数器
                    broadcaster->m_broadcastCounter++;
                    
                    // 每广播100次数据，打印一次调试信息
                    if (broadcaster->m_broadcastCounter % 100 == 0) {
                        qDebug() << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") << " 已广播" << broadcaster->m_broadcastCounter << "次数据，向" << 
                                 broadcaster->m_broadcastAddress << ":" << broadcaster->m_broadcastPort << "发送了" << bytesWritten << "字节的数据";
                    }
                }
            }
        }
        
        // 重新添加缓冲区到队列，但只在广播状态且设备句柄有效时
        if (broadcaster && broadcaster->m_isBroadcasting && hwi) {
            waveInAddBuffer(hwi, header, sizeof(WAVEHDR));
        }
    }
    break;
    }
}