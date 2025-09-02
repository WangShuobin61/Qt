#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QString>

class database
{
public:
    database();

    bool initDatabase();
    bool insertDevice(const QString &deviceCode, 
                      const QString &name, 
                      const QString &location, 
                      const QString &devIP, 
                      quint16 devPort, 
                      const QString &videoIP, 
                      quint16 videoPort, 
                      const QString &remark);

    QList<QStringList> getDevices(int limit = 99);

    bool deleteDevice(int deviceCode);
    
    bool updateSensorInfo(const QString &deviceCode,       // 设备编码
                          const QString &weather,          // 天气
                          double temperature,              // 温度
                          double humidity,                 // 湿度
                          double wind_speed,               // 风速
                          const QString &wind_direction,   // 风向
                          int visibility,                  // 能见度
                          double rainfall,                 // 降雨量
                          const QString &gate_status,      // 门状态
                          const QString &light_status,     // 灯状态
                          const QString &speaker_status,   // 喇叭状态
                          int enter_car,                   // 进入车辆数
                          const QString &log_time);        // 日志时间

private:
    QSqlDatabase m_db;
    
};

#endif // DATABASE_H
