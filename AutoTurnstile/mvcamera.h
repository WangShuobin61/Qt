// #ifndef MVCAMERA_H
// #define MVCAMERA_H
// #include "HCNetSDK.h"
// #include "plaympeg4.h"
// #include "DecodeCardSdk.h"
// #include "datatype.h"
// #include <QThread>
// #include <QVector>
// #include <QMutex>
// #include <QMap>

// using namespace std;

// typedef struct STRU_CHANNEL_INFO
// {
//     char    chChanName[40];     //通道名称
//     int		iChanIndex;			//监控通道号 = 数组索引+startchan
//     int		iPicResolution;				//图片分辨率
//     int		iPicQuality;				//图片质量
//     char	chAccessChanIP[16];     //ip接入通道的ip地址
//     BOOL    bEnable;              //是否有效
//     NET_DVR_DECODERCFG_V30  struDecodercfg;   //通道的解码器信息
//     STRU_CHANNEL_INFO()
//     {
//         chChanName[0]       ='\0';
//         iChanIndex          = -1;
//         iPicResolution		= 0;
//         iPicQuality			= 2;
//         chAccessChanIP[0]	= '\0';
//         bEnable             = FALSE;
//     }
// }CHANNEL_INFO,*pCHANNEL_INFO;

// typedef struct STRU_DEVICE_INFO
// {

//     LONG    lLoginID;
//     int		iDeviceChanNum;		    //设备的通道数
//     int		iStartChan;				//设备开始通道号
//     int 	iIPChanNum;				//最大数字通道个数
//     int 	iIPStartChan;			//数字通道起始通道号
//     int		iEnableChanNum;			//有效通道数
//     BOOL    bIPRet;                 //是否支持ip接入

//     CHANNEL_INFO struChanInfo[MAX_CHANNUM_V30];


//     STRU_DEVICE_INFO()
//     {
//         lLoginID = -1;
//         iDeviceChanNum      =  -1;
//         iStartChan          = 0;
//         iIPChanNum          = 0;
//         iEnableChanNum      = -1;
//         bIPRet              = FALSE;
//     }
// }LOCAL_DEVICE_INFO,*pLOCAL_DEVICE_INFO;

// class mvcamera : public QObject
// {

//     Q_OBJECT
// public:
//     static mvcamera* GetInstance() //获取实例
//     {
//         static mvcamera s_Instance;
//         return &s_Instance;
//     }
//     mvcamera();
//     ~mvcamera();
//     //登录
//     bool login(const QString &ip, int port, const QString &username, const QString &password);
//     //播放
//     bool startPlay(const int& iChanIndex,const int& winId);
//     //停止
//     void stopPlay();

// private:
//     //登录信息
//     LOCAL_DEVICE_INFO m_struDeviceInfo;
//     //播放句柄
//     LONG m_lPlayHandle;
// };

// #endif // MVCAMERA_H
