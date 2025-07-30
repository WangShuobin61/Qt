#ifndef NETWORKWORKER_H
#define NETWORKWORKER_H

#include <QObject>
#include <QTcpSocket>
#include <QString>
#include <QByteArray>

class NetworkWorker : public QObject {
    Q_OBJECT
public:
    explicit NetworkWorker(const QString &ip, int port, const QByteArray &command, QObject *parent = nullptr);

signals:
    void resultReady(bool success, const QString &error);
    void finished();
    void closeFloatingWindow();

public slots:
    void doWork();

private:
    QString ip;
    int port;
    QByteArray command;
};

#endif // NETWORKWORKER_H