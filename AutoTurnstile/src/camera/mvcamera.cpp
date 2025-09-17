#include "mvcamera.h"
#include <QDebug>
#include <QImage>
#include <QCoreApplication>
#include <QBuffer>
#include <QDir>
#include "HCNetSDK.h"
#include <plaympeg4.h>
#include <DecodeCardSdk.h>
#include <datatype.h>

// 初始化静态成员变量
bool HASCamera::s_sdkInitialized = false;
QMutex HASCamera::s_initMutex;

// 初始化SDK
void HASCamera::initializeSDK()
{
    QMutexLocker locker(&s_initMutex);
    if (!s_sdkInitialized)
    {
        // 初始化SDK
        NET_DVR_Init();
        
        // 开启日志功能
        DWORD nLogLevel = 3; // 输出ERROR、DEBUG和INFO等所有信息
        const char* strLogDirConst = "C:\\SdkLog\\"; // Windows默认日志路径
        char* strLogDir = const_cast<char*>(strLogDirConst); // 移除const限定符
        BOOL bAutoDel = TRUE; // 自动删除超出限制的日志文件
        NET_DVR_SetLogToFile(nLogLevel, strLogDir, bAutoDel);
        
        s_sdkInitialized = true;
        qDebug() << "HCNetSDK initialized successfully";
    }
}

HASCamera::HASCamera()
    : m_lPlayHandle(-1)
    , m_lVoiceComHandle(-1)
{
    // 初始化SDK（仅在首次创建实例时调用）
    initializeSDK();
    
    // 初始化设备信息
    m_struDeviceInfo.lLoginID = -1;
    m_struDeviceInfo.iDeviceChanNum = -1;
    m_struDeviceInfo.iStartChan = 0;
    m_struDeviceInfo.iIPChanNum = 0;
    m_struDeviceInfo.iIPStartChan = 0;
    m_struDeviceInfo.iEnableChanNum = -1;
    m_struDeviceInfo.bIPRet = FALSE;
}

HASCamera::~HASCamera()
{
    // 停止播放
    stopPlay();
    
    // 登出设备
    if (m_struDeviceInfo.lLoginID != -1)
    {
        NET_DVR_Logout(m_struDeviceInfo.lLoginID);
        m_struDeviceInfo.lLoginID = -1;
    }
    
    // 注意：SDK的清理由系统决定，不在这里处理，以避免多实例冲突
}

//登录
bool HASCamera::login(const QString &ip, int port, const QString &username, const QString &password)
{
    // 先停止当前的播放
    stopPlay();
    
    // 如果已经登录，先登出
    if (m_struDeviceInfo.lLoginID != -1)
    {
        NET_DVR_Logout(m_struDeviceInfo.lLoginID);
        m_struDeviceInfo.lLoginID = -1;
    }
    
    // 保存相机信息
    m_cameraIP = ip;
    m_cameraPort = port;
    m_username = username;
    m_password = password;
    
    // 登录设备
    NET_DVR_DEVICEINFO_V30 DeviceInfoTmp;
    memset(&DeviceInfoTmp, 0, sizeof(NET_DVR_DEVICEINFO_V30));

    LONG lLoginID = NET_DVR_Login_V30(ip.toLocal8Bit().data(), port,
                                      username.toLocal8Bit().data(),
                                      password.toLocal8Bit().data(),
                                      &DeviceInfoTmp);
    
    if (lLoginID == -1)
    {
        DWORD err = NET_DVR_GetLastError();
        qDebug() << "登录失败，错误代码：" << err << " IP：" << ip;
        return false;
    }

    // 保存设备信息
    m_struDeviceInfo.lLoginID = lLoginID;
    m_struDeviceInfo.iDeviceChanNum = DeviceInfoTmp.byChanNum;
    m_struDeviceInfo.iIPChanNum = DeviceInfoTmp.byIPChanNum;
    m_struDeviceInfo.iStartChan = DeviceInfoTmp.byStartChan;
    m_struDeviceInfo.iIPStartChan = DeviceInfoTmp.byStartDChan;
    
    qDebug() << "登录成功，IP：" << ip;
    return true;
}

//音频数据回调函数
void CALLBACK VoiceDataCallBack(LONG lVoiceComHandle, char *pRecvDataBuffer, DWORD dwBufSize, BYTE byAudioFlag, void* pUser)
{
    // 此处可以处理接收到的音频数据
    // 在这个简单实现中，我们不做任何处理
}

//开始播放
bool HASCamera::startPlay(const int &iChanIndex, const int& winId, bool enableAudio)
{
    // 检查是否已登录
    if (m_struDeviceInfo.lLoginID == -1)
    {
        qDebug() << "未登录设备，无法播放视频";
        return false;
    }
    
    // 先停止当前的播放
    stopPlay();
    
    // 设置播放参数
    NET_DVR_CLIENTINFO ClientInfo;
    ClientInfo.hPlayWnd = (HWND)winId;
    ClientInfo.lChannel = iChanIndex + 1; // 通道号从1开始
    ClientInfo.lLinkMode = 0; // 主码流
    ClientInfo.sMultiCastIP = NULL;
    
    // 开始实时预览
    m_lPlayHandle = NET_DVR_RealPlay_V30(m_struDeviceInfo.lLoginID, &ClientInfo, NULL, NULL, TRUE);
    
    if (m_lPlayHandle == -1)
    {
        DWORD err = NET_DVR_GetLastError();
        qDebug() << "播放失败，错误代码：" << err << " IP：" << m_cameraIP;
        return false;
    }
    
    // 如果需要开启音频
    if (enableAudio)
    {
        // 启动语音通信
        m_lVoiceComHandle = NET_DVR_StartVoiceCom_V30(m_struDeviceInfo.lLoginID, iChanIndex, FALSE, VoiceDataCallBack, this);
        
        if (m_lVoiceComHandle == -1)
        {
            DWORD err = NET_DVR_GetLastError();
            qDebug() << "音频开启失败，错误代码：" << err << " IP：" << m_cameraIP;
            // 音频开启失败不影响视频播放
        }
        else
        {
            qDebug() << "音频开启成功，IP：" << m_cameraIP;
        }
    }
    
    qDebug() << "播放成功，IP：" << m_cameraIP << " 通道：" << iChanIndex;
    return true;
}

//停止播放
void HASCamera::stopPlay()
{
    // 停止视频播放
    if (m_lPlayHandle != -1)
    {
        NET_DVR_StopRealPlay(m_lPlayHandle);
        m_lPlayHandle = -1;
    }
    
    // 停止语音通信
    if (m_lVoiceComHandle != -1)
    {
        NET_DVR_StopVoiceCom(m_lVoiceComHandle);
        m_lVoiceComHandle = -1;
    }
}

// ===================== CameraManager实现 =====================

// 在指定窗口打开指定摄像头的实时预览
bool CameraManager::openCameraPreview(const QString &ip, int port, const QString &username, const QString &password, HWND winId, int channelIndex, bool enableAudio)
{
    QMutexLocker locker(&m_mutex);
    
    // 检查窗口是否已关联相机
    if (m_cameraInstances.contains(winId))
    {
        // 先关闭原有的预览
        closeCameraPreview(winId);
    }
    
    // 创建新的相机实例
    HASCamera* camera = new HASCamera();
    
    // 登录相机
    bool loginSuccess = camera->login(ip, port, username, password);
    if (!loginSuccess)
    {
        delete camera;
        return false;
    }
    
    // 开始播放视频，传递enableAudio参数
    bool playSuccess = camera->startPlay(channelIndex, (int)winId, enableAudio);
    if (!playSuccess)
    {
        delete camera;
        return false;
    }
    
    // 保存相机实例
    m_cameraInstances[winId] = camera;
    
    qDebug() << "摄像头预览成功启动，IP：" << ip << " 窗口句柄：" << winId;
    if (enableAudio) {
        qDebug() << "音频功能已启用";
    }
    return true;
}

// 关闭指定窗口的摄像头预览
void CameraManager::closeCameraPreview(HWND winId)
{
    QMutexLocker locker(&m_mutex);
    
    if (m_cameraInstances.contains(winId))
    {
        HASCamera* camera = m_cameraInstances[winId];
        delete camera;
        m_cameraInstances.remove(winId);
        qDebug() << "关闭摄像头预览，窗口句柄：" << winId;
    }
}

// 关闭所有摄像头预览
void CameraManager::closeAllCameraPreviews()
{
    QMutexLocker locker(&m_mutex);
    
    qDebug() << "关闭所有摄像头预览，共" << m_cameraInstances.size() << "个";
    
    // 遍历并删除所有相机实例
    for (auto it = m_cameraInstances.begin(); it != m_cameraInstances.end();)
    {
        delete it.value();
        it = m_cameraInstances.erase(it);
    }
}
