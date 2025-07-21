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
    bool insertDevice(const QString &deviceCode, const QString &name, const QString &location, const QString &devIP, quint16 devPort, const QString &videoIP, quint16 videoPort, const QString &remark);
    QList<QStringList> getDevices(int limit = 99);
    bool deleteDevice(int deviceCode);

private:
    QSqlDatabase m_db;
};

#endif // DATABASE_H
