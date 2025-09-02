#ifndef TCP_SERVER_H
#define TCP_SERVER_H

#include <QTcpServer>
#include <QMap>
#include <QTimer>
#include <QJsonObject>
#include "database.h" // 包含数据库头文件

class QTcpSocket;
class ClientConnection;

class TcpServer : public QObject
{
    Q_OBJECT
public:
    explicit TcpServer(database* db, QObject *parent = nullptr);
    ~TcpServer();
    
    bool start(quint16 port);

private slots:
    void handleNewConnection();
    void cleanupDeadConnections();
    void handleSensorData(const QString& deviceCode, const QJsonObject& data);

private:
    QTcpServer m_server;
    QMap<QTcpSocket*, ClientConnection*> m_connections;
    QTimer m_cleanupTimer;
    database* m_database; // 数据库对象指针
};

#endif // TCP_SERVER_H
