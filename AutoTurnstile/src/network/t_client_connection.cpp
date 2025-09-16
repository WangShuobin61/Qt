#include "t_client_connection.h"
#include <QJsonDocument>
#include <QJsonParseError>
#include <QHostAddress>
#include <QDebug>

ClientConnection::ClientConnection(QTcpSocket* socket, QObject *parent)
    : QObject(parent), m_socket(socket)
{
    // 检查socket指针是否有效
    if (!m_socket) {
        qCritical() << "Socket pointer is null in ClientConnection constructor: ClientConnection构造函数中socket指针为空";
        return;
    }
    
    // 将socket的父对象设置为this，确保socket生命周期由ClientConnection管理
    m_socket->setParent(this);
    
    qInfo() << "New connection from:" << socket->peerAddress().toString();
    
    // 设置65秒空闲超时
    m_idleTimer.setSingleShot(true);
    m_idleTimer.setInterval(65000);
    connect(&m_idleTimer, &QTimer::timeout, this, [this]() {        
        if (m_socket) {
            qWarning() << "Connection timeout from : 连接超时 (65秒无数据)" << m_socket->peerAddress().toString();
            // 确保在删除对象前断开所有信号槽连接
            disconnect(m_socket, nullptr, this, nullptr);
            m_socket->disconnectFromHost();
        }
    });
    
    // 首次启动计时器
    qDebug() << "Starting idle timer for" << m_socket->peerAddress().toString();
    resetIdleTimer();
    
    // 数据接收处理
    connect(m_socket, &QTcpSocket::readyRead, this, &ClientConnection::processData);
    
    // 错误处理
    connect(m_socket, &QTcpSocket::errorOccurred, this, &ClientConnection::handleConnectionError);
    
    // 自动删除，由TcpServer统一管理生命周期
    // connect(m_socket, &QTcpSocket::disconnected, this, &ClientConnection::deleteLater);
}

ClientConnection::~ClientConnection()
{
    qDebug() << "ClientConnection destructor called for" << (m_socket ? m_socket->peerAddress().toString() : "unknown address ： 未知地址");
    
    // 取消所有信号槽连接，防止在析构过程中触发信号
    disconnect();
    
    // 停止计时器，避免在析构过程中超时触发
    m_idleTimer.stop();
    
    // 由于设置了父对象关系，Qt会自动处理socket的生命周期
    // 不需要在这里手动删除m_socket，避免潜在的双重删除问题
    m_socket = nullptr; // 防止悬挂指针
}

void ClientConnection::processData()
{
    // 检查socket指针是否有效
    if (!m_socket) {
        qCritical() << "Socket pointer is null in processData: processData中socket指针为空";
        return;
    }
    
    // 重置空闲计时器
    qDebug() << "Resetting idle timer for：重置空闲定时器" << m_socket->peerAddress().toString();
    resetIdleTimer();
    
    // 读取数据到缓冲区
    QByteArray newData = m_socket->readAll();
    m_dataBuffer.append(newData);
    
    // 打印接收到的原始数据
    qDebug() << "Received raw data from ：接收原始数据" << m_socket->peerAddress().toString() << ":" << newData;
    
    // 尝试解析数据
    parseData();
}

void ClientConnection::handleConnectionError(QAbstractSocket::SocketError error)
{
    if (m_socket) {
        qWarning() << "Socket error : 连接错误" << error << "-" << m_socket->errorString() << "for" << m_socket->peerAddress().toString();
    } else {
        qWarning() << "Socket error : 连接错误" << error << "- Socket pointer is null";
    }
}

void ClientConnection::parseData()
{
    // 检查socket指针是否有效
    if (!m_socket) {
        qCritical() << "Socket pointer is null in parseData: parseData中socket指针为空";
        return;
    }
    
    // 尝试解析整个缓冲区作为完整的JSON对象
    if (!m_dataBuffer.isEmpty()) {
        // 添加缓冲区大小检查，防止脏数据导致内存泄漏
        const int MAX_BUFFER_SIZE = 1024 * 10; // 10KB
        if (m_dataBuffer.size() > MAX_BUFFER_SIZE) {
            qWarning() << "Buffer size exceeded maximum limit, cleaning up potential garbage data: 缓冲区大小超过限制，清理可能的脏数据";
            
            // 查找最后一个JSON对象的开始位置，如果存在则保留之后的数据
            int lastStartPos = m_dataBuffer.lastIndexOf('{');
            if (lastStartPos != -1 && lastStartPos < m_dataBuffer.size() - 10) { // 确保后面有足够的数据
                qDebug() << "Keeping potential JSON data after position: 保留位置后的潜在JSON数据" << lastStartPos;
                m_dataBuffer = m_dataBuffer.mid(lastStartPos);
            } else {
                // 如果没有找到合理的JSON开始位置，清空整个缓冲区
                qWarning() << "No valid JSON structure found, clearing entire buffer: 未找到有效的JSON结构，清空整个缓冲区";
                m_dataBuffer.clear();
                return;
            }
        }
        
        // 先尝试直接解析整个缓冲区
        if (tryParseJson(m_dataBuffer)) {
            m_dataBuffer.clear();
            return;
        }
        
        // 如果直接解析失败，我们需要找到完整的JSON对象
        // 查找JSON对象的开始和结束位置
        int startPos = m_dataBuffer.indexOf('{');
        int endPos = m_dataBuffer.lastIndexOf('}');
        
        // 如果找到了完整的JSON对象（有开始和结束标记）
        if (startPos != -1 && endPos != -1 && endPos > startPos) {
            QByteArray jsonData = m_dataBuffer.mid(startPos, endPos - startPos + 1);
            
            if (tryParseJson(jsonData)) {
                // 如果解析成功，移除已解析的部分
                m_dataBuffer = m_dataBuffer.mid(endPos + 1);
                
                // 递归调用，继续解析剩余数据
                parseData();
            }
        }
    }
}

bool ClientConnection::tryParseJson(const QByteArray &data)
{
    // 首先检查socket指针是否有效
    if (!m_socket) {
        qCritical() << "Socket pointer is null when parsing JSON: 解析JSON时socket指针为空";
        return false;
    }
    
    // 预先获取并存储客户端地址信息
    QString peerAddress = m_socket->peerAddress().toString();
    
    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(data, &error);
    
    if (error.error != QJsonParseError::NoError) {
        qWarning() << "JSON parse error from ：JSON解析错误" << peerAddress << ":" << error.errorString();
        return false;
    }
    
    if (!doc.isObject()) {
        qWarning() << "Invalid JSON format from ：无效的JSON格式" << peerAddress;
        return false;
    }
    
    QJsonObject json = doc.object();
    
    // 打印解析后的JSON数据
    qDebug() << "Successfully parsed JSON data from ：成功解析JSON数据" << peerAddress << ":" << QJsonDocument(json).toJson(QJsonDocument::Compact);
    
    // 检查必要的字段是否存在
    QString deviceId;
    if (json.contains("deviceCode")) {
        deviceId = json["deviceCode"].toString();
    } else if (json.contains("device_code")) {
        // 添加对device_code字段的支持，正确处理数字类型
        if (json["device_code"].isDouble()) {
            // 如果是数字类型，先获取数值再转换为字符串
            deviceId = QString::number(json["device_code"].toDouble(), 'f', 0);
        } else {
            // 否则直接获取字符串
            deviceId = json["device_code"].toString();
        }
        qInfo() << "Using device_code as deviceCode: 使用device_code作为deviceCode" << deviceId;
    } else {
        qWarning() << "Missing required identifier fields (deviceCode/device_code) in data from ：数据中缺少必要的标识符字段" << peerAddress;
        return false;
    }
    
    // 发出解析完成的信号
    emit sensorDataParsed(deviceId, json);
    return true;
}

void ClientConnection::resetIdleTimer()
{
    // 停止之前的计时器（如果正在运行）
    m_idleTimer.stop();
    // 重新启动计时器
    m_idleTimer.start();
    qDebug() << "Idle timer reset to 65 seconds for" << (m_socket ? m_socket->peerAddress().toString() : "unknown address");
}