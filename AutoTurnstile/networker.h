#ifndef NETWORKER_H
#define NETWORKER_H

#include <QTcpSocket>
#include <QString>

class networker
{
public:
    networker();
    bool sendCommand(const QString &ip, int port, const QByteArray &command);
};

#endif // NETWORKER_H
