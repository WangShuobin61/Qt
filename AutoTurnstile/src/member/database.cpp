#include "database.h"
#include <QDir>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>

//作用：数据库类构造函数
database::database() {
    m_db = QSqlDatabase::addDatabase("QSQLITE"); // 添加SQLite数据库驱动
}

bool database::initDatabase() {
    // 检查连接是否已经建立
    if (m_db.isValid() && m_db.isOpen()) {
        // 连接已存在，无需再次初始化
        return true;
    }
    
    QDir().mkpath("db");
    m_db.setDatabaseName("db/gate.db");

    if (!m_db.open()) {
        qDebug() << "Database error:" << m_db.lastError();
        return false;
    }

    QSqlQuery query;
    bool ok = query.exec("CREATE TABLE IF NOT EXISTS devices ("
                     "id INTEGER PRIMARY KEY," // 设备ID
                     "name TEXT NOT NULL," // 设备名称
                     "location TEXT," // 设备位置
                     "dev_ip TEXT NOT NULL," // 设备IP
                     "dev_port INTEGER NOT NULL," // 设备端口
                     "video_ip TEXT," // 视频IP
                     "video_port INTEGER," // 视频端口
                     "remark TEXT," // 备注
                     "create_time DATETIME DEFAULT CURRENT_TIMESTAMP," // 创建时间
                     "weather TEXT," // 天气
                     "temperature REAL," // 温度
                     "humidity REAL," // 湿度
                     "wind_speed REAL," // 风速
                     "wind_direction TEXT," // 风向
                     "visibility INTEGER," // 能见度
                     "rainfall REAL," // 降雨量
                     "gate_status TEXT," // 门状态
                     "light_status TEXT," //灯状态
                     "speaker_status TEXT," // 喇叭状态
                     "enter_car INTEGER," // 车流量（每小时）
                     "log_time DATETIME)"); // 录入时间

    if (!ok) qDebug() << "Create table error:" << query.lastError();
    return ok;
}

//作用：从数据库中获取所有设备记录
QList<QStringList> database::getDevices(int limit) {
    QList<QStringList> result;
    QSqlQuery query;
    query.prepare("SELECT * FROM devices ORDER BY create_time DESC LIMIT ?");
    query.addBindValue(limit);

    if(query.exec()) {
        while(query.next()) {
            QStringList row;
            QSqlRecord record = query.record();
            int devices_sum = record.count();
            for(int i=0; i<devices_sum; i++) //遍历数据库字段
            {
                row << query.value(i).toString();
            }
            result.append(row);
        }
    } else {
        qDebug() << "Query error:" << query.lastError();
    }
    return result;
}

//作用：根据主键匹配删除数据库记录
bool database::deleteDevice(int deviceCode) {
    QSqlQuery query;
    query.prepare("DELETE FROM devices WHERE id = ?");
    query.addBindValue(QString::number(deviceCode));

    bool ok = query.exec();
    if (!ok) qDebug() << "Delete error:" << query.lastError().text() << "Code:" << deviceCode;
    return ok;
}

//作用：向数据库中添加设备记录
bool database::insertDevice(const QString &deviceCode, const QString &name, const QString &location, const QString &devIP, quint16 devPort, const QString &videoIP, quint16 videoPort, const QString &remark) {
    QSqlQuery query;

    // 先检查记录是否存在
    query.prepare("SELECT COUNT(*) FROM devices WHERE id = ?");
    query.addBindValue(deviceCode);
    if (!query.exec() || !query.next()) {
        qDebug() << "Check existence error:" << query.lastError();
        return false;
    }

    int count = query.value(0).toInt();

    if (count > 0) {
        // 记录存在，执行更新
        query.prepare("UPDATE devices SET name = ?, location = ?, dev_ip = ?, dev_port = ?, "
                      "video_ip = ?, video_port = ?, remark = ? WHERE id = ?");
        query.addBindValue(name);
        query.addBindValue(location);
        query.addBindValue(devIP);
        query.addBindValue(devPort);
        query.addBindValue(videoIP);
        query.addBindValue(videoPort);
        query.addBindValue(remark);
        query.addBindValue(deviceCode);
    } else {
        // 记录不存在，执行插入
        query.prepare("INSERT INTO devices (id, name, location, dev_ip, dev_port, video_ip, video_port, remark) "
                      "VALUES (?, ?, ?, ?, ?, ?, ?, ?)");
        query.addBindValue(deviceCode);
        query.addBindValue(name);
        query.addBindValue(location);
        query.addBindValue(devIP);
        query.addBindValue(devPort);
        query.addBindValue(videoIP);
        query.addBindValue(videoPort);
        query.addBindValue(remark);
    }

    bool ok = query.exec();
    if (!ok) qDebug() << "Operation error:" << query.lastError();
    return ok;
}

//作用：根据设备编号更新传感器信息，使用特殊标记值决定是否更新字段
bool database::updateSensorInfo(const QString &deviceCode, const QString &weather, double temperature, double humidity, double wind_speed, const QString &wind_direction, int visibility, double rainfall, const QString &gate_status, const QString &light_status, const QString &speaker_status, int enter_car, const QString &log_time) {
    // 特殊标记值定义
    const double TEMP_NO_CHANGE = -999.0;       // 温度未改变标记
    const double HUMIDITY_NO_CHANGE = -1.0;     // 湿度未改变标记
    const double WIND_SPEED_NO_CHANGE = -1.0;   // 风速未改变标记
    const double RAINFALL_NO_CHANGE = -1.0;     // 降雨量未改变标记
    const int VISIBILITY_NO_CHANGE = -1;        // 能见度未改变标记
    const int ENTER_CAR_NO_CHANGE = -1;         // 车流量未改变标记
    const QString STRING_NO_CHANGE = "__NO_CHANGE__";  // 字符串未改变标记
    
    QSqlQuery query;
    
    // 首先查询当前记录的所有字段值
    query.prepare("SELECT weather, temperature, humidity, wind_speed, wind_direction, "
                 "visibility, rainfall, gate_status, light_status, speaker_status, enter_car, log_time "
                 "FROM devices WHERE id = ?");
    query.addBindValue(deviceCode);
    
    if (!query.exec() || !query.next()) {
        qDebug() << "查询设备信息失败:" << query.lastError();
        return false;
    }
    
    // 获取原始值
    QString originalWeather = query.value(0).toString();
    double originalTemperature = query.value(1).toDouble();
    double originalHumidity = query.value(2).toDouble();
    double originalWindSpeed = query.value(3).toDouble();
    QString originalWindDirection = query.value(4).toString();
    int originalVisibility = query.value(5).toInt();
    double originalRainfall = query.value(6).toDouble();
    QString originalGateStatus = query.value(7).toString();
    QString originalLightStatus = query.value(8).toString();
    QString originalSpeakerStatus = query.value(9).toString();
    int originalEnterCar = query.value(10).toInt();
    QString originalLogTime = query.value(11).toString();
    
    // 准备更新语句，更新所有字段
    query.prepare("UPDATE devices SET weather = ?, temperature = ?, humidity = ?, wind_speed = ?, "
                  "wind_direction = ?, visibility = ?, rainfall = ?, gate_status = ?, "
                  "light_status = ?, speaker_status = ?, enter_car = ?, log_time = ? WHERE id = ?");
    
    // 根据特殊标记值决定使用新值还是原始值
    query.addBindValue(weather == STRING_NO_CHANGE ? originalWeather : weather);
    query.addBindValue(temperature == TEMP_NO_CHANGE ? originalTemperature : temperature);
    query.addBindValue(humidity == HUMIDITY_NO_CHANGE ? originalHumidity : humidity);
    query.addBindValue(wind_speed == WIND_SPEED_NO_CHANGE ? originalWindSpeed : wind_speed);
    query.addBindValue(wind_direction == STRING_NO_CHANGE ? originalWindDirection : wind_direction);
    query.addBindValue(visibility == VISIBILITY_NO_CHANGE ? originalVisibility : visibility);
    query.addBindValue(rainfall == RAINFALL_NO_CHANGE ? originalRainfall : rainfall);
    query.addBindValue(gate_status == STRING_NO_CHANGE ? originalGateStatus : gate_status);
    query.addBindValue(light_status == STRING_NO_CHANGE ? originalLightStatus : light_status);
    query.addBindValue(speaker_status == STRING_NO_CHANGE ? originalSpeakerStatus : speaker_status);
    query.addBindValue(enter_car == ENTER_CAR_NO_CHANGE ? originalEnterCar : enter_car);
    query.addBindValue(log_time == STRING_NO_CHANGE ? originalLogTime : log_time);
    query.addBindValue(deviceCode);
    
    // 执行更新操作
    bool ok = query.exec();
    if (!ok) {
        qDebug() << "Update sensor info error:" << query.lastError();
    }
    
    return ok;
}
