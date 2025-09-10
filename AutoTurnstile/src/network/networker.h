#ifndef NETWORKER_H
#define NETWORKER_H

#include <QObject>
#include <QString>
#include <QByteArray>
#include <QTimer>

class networker : public QObject
{
    Q_OBJECT
public:
    explicit networker(QObject *parent = nullptr);
    void sendCommand(const QString &ip, int port, const QByteArray &command, const QString &deviceCode = "", const QString &deviceName = "");

private slots:
    void onCloseFloatingWindowReceived();

private:
    QTimer *m_debounceTimer;
    bool m_isDebouncing;

signals:
    void commandSent(bool success, const QString &error, const QString &deviceCode, const QString &deviceName);
    void closeFloatingWindow();
};

#endif // NETWORKER_H
