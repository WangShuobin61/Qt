#ifndef T_CLIENT_CONNECTION_H
#define T_CLIENT_CONNECTION_H

#include <QObject>
#include <QTcpSocket>
#include <QTimer>
#include <QJsonObject>

class ClientConnection : public QObject
{
    Q_OBJECT
public:
    explicit ClientConnection(QTcpSocket* socket, QObject *parent = nullptr);
    ~ClientConnection();

signals:
    void sensorDataParsed(const QString& deviceCode, const QJsonObject& data);

private slots:
    void processData();
    void handleConnectionError(QAbstractSocket::SocketError error);

private:
    void parseData();
    void resetIdleTimer();
    bool tryParseJson(const QByteArray &data);

private:
    QTcpSocket* m_socket;
    QTimer m_idleTimer;
    QByteArray m_dataBuffer;
};

#endif // CLIENT_CONNECTION_H