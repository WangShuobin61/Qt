#ifndef CONTROLLOG_H
#define CONTROLLOG_H

#include <QString>
#include <QMutex>
#include <QTextEdit>

class ControlLog {
public:
    static void writeLog(const QString &writer, const QString &content, int importance);
    // 读取日志，默认读取当天的日志
    static QStringList readLog(int lastLines, const QString &date = "");
    static void trimLog(int maxLines);
    // 槽函数：当日志更新时调用，用于更新日志显示
    static void onLogUpdated(const QStringList &logLines, QTextEdit *logTextEdit);
private:
    static QMutex mutex;
};

#endif // CONTROLLOG_H