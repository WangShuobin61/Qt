#include "mvcamera.h"
#include "controllog.h"

#include <QDebug>
#include <QImage>
#include <QCoreApplication>
#include <QString>
#include <QBuffer>
#include <QDir>
#include "HCNetSDK.h"
#include <plaympeg4.h>
#include <DecodeCardSdk.h>
#include <datatype.h>

mvcamera::mvcamera()
{
    // 初始化
    NET_DVR_Init();
    // 设置连接超时时间3秒，重试1次
    NET_DVR_SetConnectTime(15000, 1);
    // 设置自动重连
    NET_DVR_SetReconnect(10000, true);
}
mvcamera::~mvcamera()
{
    NET_DVR_Logout(m_struDeviceInfo.lLoginID);
    NET_DVR_Cleanup();
}
//登录
bool mvcamera::login(const QString &ip, int port, const QString &username, const QString &password)
{
    NET_DVR_DEVICEINFO_V30 DeviceInfoTmp;
    memset(&DeviceInfoTmp,0,sizeof(NET_DVR_DEVICEINFO_V30));

    LONG lLoginID = NET_DVR_Login_V30(ip.toLocal8Bit().data(), port,
                                      username.toLocal8Bit().data(),
                                      password.toLocal8Bit().data(),
                                      &DeviceInfoTmp);
    if(lLoginID == -1)
    {
        DWORD err=NET_DVR_GetLastError();
        qDebug()<<"错误代码："<<err;
        return false;
    }

    m_struDeviceInfo.lLoginID = lLoginID;
    m_struDeviceInfo.iDeviceChanNum = DeviceInfoTmp.byChanNum;
    m_struDeviceInfo.iIPChanNum = DeviceInfoTmp.byIPChanNum;
    m_struDeviceInfo.iStartChan  = DeviceInfoTmp.byStartChan;
    m_struDeviceInfo.iIPStartChan  = DeviceInfoTmp.byStartDChan;

    return true;
}



//开始播放
bool mvcamera::startPlay(const int &iChanIndex,const int& winId)
{
    NET_DVR_CLIENTINFO ClientInfo;
    ClientInfo.hPlayWnd     = (HWND)winId;
    ClientInfo.lChannel     = iChanIndex + 1;
    ClientInfo.lLinkMode    = 0;
    ClientInfo.sMultiCastIP = NULL;

    m_lPlayHandle = NET_DVR_RealPlay_V30(m_struDeviceInfo.lLoginID,&ClientInfo,NULL,NULL,TRUE);
    if(-1 == m_lPlayHandle)
    {
        DWORD err=NET_DVR_GetLastError();
        qDebug()<<"错误代码："<<err;
        return false;
    }
    return true;
}


//停止播放
void mvcamera::stopPlay()
{
    if(m_lPlayHandle != -1)
    {
        NET_DVR_StopRealPlay(m_lPlayHandle);
        m_lPlayHandle=-1;
    }
}
