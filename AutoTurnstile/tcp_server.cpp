#include "tcp_server.h"
#include "t_client_connection.h"
#include <QTcpSocket>
#include <QDebug>

TcpServer::TcpServer(database* db, QObject *parent) 
    : QObject(parent), m_database(db)
{
    // 设置清理定时器：每分钟清理一次无效连接
    m_cleanupTimer.setInterval(60000);
    connect(&m_cleanupTimer, &QTimer::timeout, this, &TcpServer::cleanupDeadConnections);
}
 
TcpServer::~TcpServer()
{
    for (auto connection : m_connections) {
        delete connection;
    }
    m_server.close();
}

bool TcpServer::start(quint16 port)
{
    if (!m_server.listen(QHostAddress::Any, port)) {
        qCritical() << "Failed to start server on port; 服务器启动失败" << port << ":" << m_server.errorString();
        return false;
    }
    
    qInfo() << "Server started on port" << port;
    
    connect(&m_server, &QTcpServer::newConnection, this, &TcpServer::handleNewConnection);
    m_cleanupTimer.start();
    
    return true;
}

void TcpServer::handleNewConnection()
{
    while (m_server.hasPendingConnections()) {
        QTcpSocket* socket = m_server.nextPendingConnection();
        ClientConnection* conn = new ClientConnection(socket);
        
        m_connections.insert(socket, conn);
        
        // 连接新数据信号
        connect(conn, &ClientConnection::sensorDataParsed, 
                this, &TcpServer::handleSensorData);
        
        // 自动清理断开连接
        connect(socket, &QTcpSocket::disconnected, [this, socket](){
            qDebug() << "Connection closed from" << socket->peerAddress().toString();
            delete m_connections.take(socket);
        });
    }
}

void TcpServer::cleanupDeadConnections()
{
    for (auto it = m_connections.begin(); it != m_connections.end();) {
        QTcpSocket* socket = it.key();
        if (!socket->isValid() || socket->state() != QAbstractSocket::ConnectedState) {
            qInfo() << "Removing dead connection: 无效的连接" << socket->peerAddress().toString();
            delete it.value();
            it = m_connections.erase(it);
        } else {
            ++it;
        }
    }
}

void TcpServer::handleSensorData(const QString& deviceCode, const QJsonObject& data)
{
    // 提取JSON数据并调用数据库更新函数
    bool success = m_database->updateSensorInfo(
        deviceCode,
        data["weather"].toString(),
        data["temperature"].toDouble(),
        data["humidity"].toDouble(),
        data["wind_speed"].toDouble(),
        data["wind_direction"].toString(),
        data["visibility"].toInt(),
        data["rainfall"].toDouble(),
        data["gate_status"].toString(),
        data["light_status"].toString(),
        data["speaker_status"].toString(),
        data["enter_car"].toInt(),
        data["log_time"].toString()
    );
    
    if (!success) {
        qWarning() << "Failed to update database for device: 数据库更新失败" << deviceCode;
    }
}