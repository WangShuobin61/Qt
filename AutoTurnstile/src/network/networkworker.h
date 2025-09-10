#ifndef NETWORKWORKER_H
#define NETWORKWORKER_H

#include <QObject>
#include <QTcpSocket>
#include <QString>
#include <QByteArray>

class NetworkWorker : public QObject
{
    Q_OBJECT
public:
    explicit NetworkWorker(const QString &ip, int port, const QByteArray &command, const QString &deviceCode = "", const QString &deviceName = "", QObject *parent = nullptr);

signals:
    void resultReady(bool success, const QString &error, const QString &deviceCode, const QString &deviceName);
    void finished();
    void closeFloatingWindow();

public slots:
    void doWork();

private:
    QString ip;
    int port;
    QByteArray command;
    QString deviceCode;
    QString deviceName;
};

#endif // NETWORKWORKER_H