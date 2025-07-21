#include "database.h"
#include <QDir>
#include <QSqlQuery>
#include <QSqlError>

//作用：数据库类构造函数
database::database() {
    m_db = QSqlDatabase::addDatabase("QSQLITE");
}

//作用：初始化数据库连接
// void database::closeDatabase() {
//     if(m_db.isOpen()) {
//         m_db.close();
//     }
//     QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
// }

// void database::closeDatabase() {
//     if(m_db.isOpen()) {
//         m_db.close();
//         QSqlDatabase::removeDatabase(m_db.connectionName());
//     }
// }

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
                     "enter_car INTEGER," // 进入车（辆/小时）
                     "leave_car INTEGER," // 离开车（辆/小时）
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
            for(int i=0; i<21; i++) //遍历数据库字段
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

    bool ok = query.exec();
    if (!ok) qDebug() << "Insert error:" << query.lastError();
    return ok;
}
