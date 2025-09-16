#include "tcp_server.h"
#include "t_client_connection.h"
#include "controllog.h"
#include <QTcpSocket>
#include <QDebug>
#include <QDateTime>

TcpServer::TcpServer(database* db, QObject *parent) 
    : QObject(parent), m_database(db)
{
    // 检查数据库指针是否有效
    if (!m_database) {
        qCritical() << "Database pointer is null in TcpServer constructor: TcpServer构造函数中数据库指针为空";
    }
    
    // 设置清理定时器：每5分钟清理一次无效连接，比客户端的65秒空闲超时明显更长
    m_cleanupTimer.setInterval(300000); // 5分钟 = 300000毫秒
    connect(&m_cleanupTimer, &QTimer::timeout, this, &TcpServer::cleanupDeadConnections);
}
 
TcpServer::~TcpServer()
{
    // 停止清理定时器
    m_cleanupTimer.stop();
    
    // 安全地删除所有连接对象
    for (auto it = m_connections.begin(); it != m_connections.end();) {
        ClientConnection* conn = it.value();
        // 使用deleteLater而非直接delete，确保在事件循环中安全删除
        conn->deleteLater();
        it = m_connections.erase(it);
    }
    
    // 关闭服务器
    m_server.close();
}

bool TcpServer::start(quint16 port)
{
    if (!m_server.listen(QHostAddress::Any, port)) {
        qCritical() << "Failed to start server on port; 服务器启动失败" << port << ":" << m_server.errorString();
        return false;
    }
    
    qInfo() << "Server started on port 服务器在端口上启动" << port;
    
    connect(&m_server, &QTcpServer::newConnection, this, &TcpServer::handleNewConnection);
    m_cleanupTimer.start();
    
    return true;
}

void TcpServer::handleNewConnection()
{
    while (m_server.hasPendingConnections()) {
        QTcpSocket* socket = m_server.nextPendingConnection();
        ClientConnection* conn = new ClientConnection(socket, this); // 设置父对象为TcpServer
        
        m_connections.insert(socket, conn);
        
        // 连接新数据信号
        connect(conn, &ClientConnection::sensorDataParsed, 
                this, &TcpServer::handleSensorData);
        
        // 自动清理断开连接
        connect(socket, &QTcpSocket::disconnected, [this, socket](){
            qDebug() << "Connection closed from 连接已关闭" << socket->peerAddress().toString();
            
            // 安全地从映射中移除并删除连接对象
            auto it = m_connections.find(socket);
            if (it != m_connections.end()) {
                ClientConnection* conn = it.value();
                // 使用deleteLater而非直接delete，确保在信号槽处理完成后再删除对象
                conn->deleteLater();
                m_connections.erase(it);
            }
        });
    }
}

void TcpServer::cleanupDeadConnections()
{
    qDebug() << "Cleaning up dead connections... Current connection count:清理死连接…当前连接数" << m_connections.size();
    
    for (auto it = m_connections.begin(); it != m_connections.end();) {
        QTcpSocket* socket = it.key();
        
        // 检查socket是否有效或是否处于连接状态
        if (!socket || !socket->isValid() || socket->state() != QAbstractSocket::ConnectedState) {
            qInfo() << "Removing dead connection: 无效的连接" << (socket ? socket->peerAddress().toString() : "unknown");
            
            ClientConnection* conn = it.value();
            // 使用deleteLater而非直接delete
            conn->deleteLater();
            it = m_connections.erase(it);
        } else {
            ++it;
        }
    }
    
    qDebug() << "清理完成，剩余连接数：" << m_connections.size();
}

void TcpServer::handleSensorData(const QString& deviceCode, const QJsonObject& data)
{
    // 检查数据库指针是否有效
    if (!m_database) {
        qCritical() << "数据库指针为空" << deviceCode;
        return;
    }
    
    try {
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
            QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss")
        );
        
        // 检查是否有错误信息
        QString errorMsg = data["error"].toString();
        if (!errorMsg.isEmpty()) {
            ControlLog::writeLog(deviceCode + "号闸机", errorMsg, 2);
        }
        
        if (!success) {
            qWarning() << "数据库更新失败" << deviceCode;
        }
        
    } catch (const std::exception& e) {
        qCritical() << "处理设备的传感器数据时发生异常" << deviceCode << ":" << e.what();
    } catch (...) {
        qCritical() << "处理设备的传感器数据时发生未知异常" << deviceCode;
    }
}