#include "database.h"
#include <QDir>
#include <QSqlQuery>
#include <QSqlError>

database::database() {
    m_db = QSqlDatabase::addDatabase("QSQLITE");
}

bool database::initDatabase() {
    QDir().mkpath("db");
    m_db.setDatabaseName("db/gate.db");
    
    if (!m_db.open()) {
        qDebug() << "Database error:" << m_db.lastError();
        return false;
    }

    QSqlQuery query;
    bool ok = query.exec("CREATE TABLE IF NOT EXISTS devices ("
                "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                "name TEXT NOT NULL,"
                "location TEXT,"
                "dev_ip TEXT NOT NULL,"
                "dev_port INTEGER NOT NULL,"
                "video_ip TEXT,"
                "video_port INTEGER,"
                "remark TEXT,"
                "create_time DATETIME DEFAULT CURRENT_TIMESTAMP)");
    
    if (!ok) qDebug() << "Create table error:" << query.lastError();
    return ok;
}

QList<QStringList> database::getDevices(int limit) {
    QList<QStringList> result;
    QSqlQuery query;
    query.prepare("SELECT * FROM devices ORDER BY create_time DESC LIMIT ?");
    query.addBindValue(limit);
    
    if(query.exec()) {
        while(query.next()) {
            QStringList row;
            for(int i=0; i<9; i++) {
                row << query.value(i).toString();
            }
            result.append(row);
        }
    } else {
        qDebug() << "Query error:" << query.lastError();
    }
    return result;
}

bool database::deleteDevice(const QString &name) {
    QSqlQuery query;
    query.prepare("DELETE FROM devices WHERE name = ?");
    query.addBindValue(name);
    
    bool ok = query.exec();
    if (!ok) qDebug() << "Delete error:" << query.lastError();
    return ok;
}

bool database::insertDevice(const QString &name, const QString &location, const QString &devIP, quint16 devPort, const QString &videoIP, quint16 videoPort, const QString &remark) {
    QSqlQuery query;
    query.prepare("INSERT INTO devices (name, location, dev_ip, dev_port, video_ip, video_port, remark) "
                  "VALUES (?, ?, ?, ?, ?, ?, ?)");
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
