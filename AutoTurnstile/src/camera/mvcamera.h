#ifndef HASCAMERA_H
#define HASCAMERA_H
#include "HCNetSDK.h"
#include "plaympeg4.h"
#include "DecodeCardSdk.h"
#include "datatype.h"
#include <QThread>
#include <QVector>
#include <QMutex>
#include <QMap>
#include <QObject>

using namespace std;

typedef struct STRU_CHANNEL_INFO
{
    char    chChanName[40];     //通道名称
    int		iChanIndex;			//监控通道号 = 数组索引+startchan
    int		iPicResolution;				//图片分辨率
    int		iPicQuality;				//图片质量
    char	chAccessChanIP[16];     //ip接入通道的ip地址
    BOOL    bEnable;              //是否有效
    NET_DVR_DECODERCFG_V30  struDecodercfg;   //通道的解码器信息
    STRU_CHANNEL_INFO()
    {
        chChanName[0]       ='\0';
        iChanIndex          = -1;
        iPicResolution		= 0;
        iPicQuality		= 2;
        chAccessChanIP[0]	= '\0';
        bEnable             = FALSE;
    }
}CHANNEL_INFO,*pCHANNEL_INFO;

typedef struct STRU_DEVICE_INFO
{

    LONG    lLoginID;
    int		iDeviceChanNum;		    //设备的通道数
    int		iStartChan;				//设备开始通道号
    int 	iIPChanNum;				//最大数字通道个数
    int 	iIPStartChan;			//数字通道起始通道号
    int		iEnableChanNum;			//有效通道数
    BOOL    bIPRet;                 //是否支持ip接入

    CHANNEL_INFO struChanInfo[MAX_CHANNUM_V30];


    STRU_DEVICE_INFO()
    {
        lLoginID = -1;
        iDeviceChanNum      =  -1;
        iStartChan          = 0;
        iIPChanNum          = 0;
        iEnableChanNum      = -1;
        bIPRet              = FALSE;
    }
}LOCAL_DEVICE_INFO,*pLOCAL_DEVICE_INFO;

// 多路相机管理器类，用于管理多个相机实例
class CameraManager
{
public:
    static CameraManager* GetInstance()
    {
        static CameraManager s_Instance;
        return &s_Instance;
    }
    
    // 在指定窗口打开指定摄像头的实时预览
    bool openCameraPreview(const QString &ip, int port, const QString &username, const QString &password, HWND winId, int channelIndex = 0, bool enableAudio = false);
    
    // 关闭指定窗口的摄像头预览
    void closeCameraPreview(HWND winId);
    
    // 关闭所有摄像头预览
    void closeAllCameraPreviews();
    
private:
    QMap<HWND, class HASCamera*> m_cameraInstances;
    QMutex m_mutex;
};


//海康相机
class HASCamera : public QObject
{
    Q_OBJECT
public:
    friend class CameraManager; // 允许CameraManager访问私有成员
    
    static HASCamera* GetInstance()
    {
        static HASCamera s_Instance;
        return &s_Instance;
    }
    HASCamera();
    ~HASCamera();
    
    //登录
    bool login(const QString &ip, int port, const QString &username, const QString &password);
    
    //播放
    bool startPlay(const int& iChanIndex, const int& winId, bool enableAudio = false);
    
    //停止
    void stopPlay();
    
    // 获取相机IP
    QString getCameraIP() const { return m_cameraIP; }
    
    // 获取相机端口
    int getCameraPort() const { return m_cameraPort; }

private:
    //登录信息
    LOCAL_DEVICE_INFO m_struDeviceInfo;
    
    //播放句柄
    LONG m_lPlayHandle;
    //语音通信句柄
    LONG m_lVoiceComHandle;
    
    // 相机信息
    QString m_cameraIP;
    int m_cameraPort;
    QString m_username;
    QString m_password;
    
    // 初始化SDK（仅在首次创建实例时调用）
    static void initializeSDK();
    
    // SDK初始化标志
    static bool s_sdkInitialized;
    static QMutex s_initMutex;
};

#endif // HASCAMERA_H
