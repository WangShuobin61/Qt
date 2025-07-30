#ifndef CONTROLLOG_H
#define CONTROLLOG_H

#include <QString>
#include <QMutex>

class ControlLog {
public:
    static void writeLog(const QString &writer, const QString &content, int importance);
    static QStringList readLog(int lastLines);
private:
    static QMutex mutex;
};

#endif // CONTROLLOG_H