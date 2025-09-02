#include "t_client_connection.h"
#include <QJsonDocument>
#include <QJsonParseError>
#include <QHostAddress>
#include <QDebug>

ClientConnection::ClientConnection(QTcpSocket* socket, QObject *parent)
    : QObject(parent), m_socket(socket)
{
    qInfo() << "New connection from:" << socket->peerAddress().toString();
    
    // 设置65秒空闲超时（略长于60秒周期）
    m_idleTimer.setSingleShot(true);
    m_idleTimer.setInterval(65000);
    connect(&m_idleTimer, &QTimer::timeout, this, [this]() {
        qWarning() << "Connection timeout from : 连接超时" << m_socket->peerAddress().toString();
        m_socket->disconnectFromHost();
    });
    
    // 首次启动计时器
    resetIdleTimer();
    
    // 数据接收处理
    connect(m_socket, &QTcpSocket::readyRead, this, &ClientConnection::processData);
    
    // 错误处理
    connect(m_socket, &QTcpSocket::errorOccurred, this, &ClientConnection::handleConnectionError);
    
    // 断开时自动删除
    connect(m_socket, &QTcpSocket::disconnected, this, &ClientConnection::deleteLater);
}

ClientConnection::~ClientConnection()
{
    if (m_socket->isValid()) {
        m_socket->disconnectFromHost();
    }
    delete m_socket;
}

void ClientConnection::processData()
{
    // 重置空闲计时器
    resetIdleTimer();
    
    // 读取数据到缓冲区
    m_dataBuffer.append(m_socket->readAll());
    
    // 尝试解析数据
    parseData();
}

void ClientConnection::handleConnectionError(QAbstractSocket::SocketError error)
{
    qWarning() << "Socket error:" << error << "-" << m_socket->errorString();
}

void ClientConnection::parseData()
{
    // 查找结束符（假设JSON之间用换行分隔）
    int pos;
    while ((pos = m_dataBuffer.indexOf('\n')) != -1) {
        QByteArray chunk = m_dataBuffer.left(pos);
        m_dataBuffer = m_dataBuffer.mid(pos + 1);
        
        if (!tryParseJson(chunk)) {
            qWarning() << "Invalid data from ：无效数据" << m_socket->peerAddress().toString() << ":" << chunk;
        }
    }
}

bool ClientConnection::tryParseJson(const QByteArray &data)
{
    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(data, &error);
    
    if (error.error != QJsonParseError::NoError) {
        qWarning() << "JSON parse error from ：JSON解析错误" << m_socket->peerAddress().toString() << ":" << error.errorString();
        return false;
    }
    
    if (!doc.isObject()) {
        qWarning() << "Invalid JSON format from ：无效的JSON格式" << m_socket->peerAddress().toString();
        return false;
    }
    
    QJsonObject json = doc.object();
    
    // 检查必要的字段是否存在
    if (!json.contains("deviceCode")) {
        qWarning() << "Missing deviceCode in data from ：数据中缺少deviceCode" << m_socket->peerAddress().toString();
        return false;
    }
    
    // 发出解析完成的信号
    emit sensorDataParsed(json["deviceCode"].toString(), json);
    return true;
}

void ClientConnection::resetIdleTimer()
{
    m_idleTimer.start();
}