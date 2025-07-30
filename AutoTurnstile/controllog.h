#ifndef CONTROLLOG_H
#define CONTROLLOG_H

#include <QString>
#include <QMutex>
#include <QTextEdit>

class ControlLog {
public:
    static void writeLog(const QString &writer, const QString &content, int importance);
    static QStringList readLog(int lastLines);
    static void trimLog(int maxLines);
    static void onLogUpdated(const QStringList &logLines, QTextEdit *logTextEdit);
private:
    static QMutex mutex;
};

#endif // CONTROLLOG_H