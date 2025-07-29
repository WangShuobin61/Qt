#ifndef NETWORKER_H
#define NETWORKER_H

#include <QObject>
#include <QString>
#include <QByteArray>
#include "networkworker.h"

class networker : public QObject
{
    Q_OBJECT
public:
    explicit networker(QObject *parent = nullptr);
    void sendCommand(const QString &ip, int port, const QByteArray &command);

signals:
    void commandSent(bool success, const QString &error);
};

#endif // NETWORKER_H
