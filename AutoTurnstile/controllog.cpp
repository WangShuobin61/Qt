#include "controllog.h"
#include <QFile>
#include <QDir>
#include <QTextStream>
#include <QDateTime>

QMutex ControlLog::mutex;

void ControlLog::writeLog(const QString &writer, const QString &content, int importance) {
    QMutexLocker locker(&mutex);
    // 创建log目录（如果不存在）
    QDir logDir("log");
    if (!logDir.exists()) {
        logDir.mkpath(".");
    }

    // 准备文件路径
    QString filePath = "log/log.txt";
    QFile file(filePath);

    // 以追加模式打开文件，如果不存在则创建
    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        return;
    }

    // 获取当前时间并格式化
    QString timeString = QDateTime::currentDateTime().toString("yyyy/MM/dd HH:mm:ss");

    // 格式化日志内容
    QString logLine = QString("[%1]<%2/%3>: %4\n").arg(timeString, writer).arg(importance).arg(content);

    // 写入文件
    QTextStream out(&file);
    out << logLine;

    // 关闭文件
    file.close();
}

QStringList ControlLog::readLog(int lastLines) {
    QString filePath = "log/log.txt";
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return QStringList();
    }

    QTextStream in(&file);
    QStringList lines;
    while (!in.atEnd()) {
        lines.append(in.readLine());
    }
    file.close();

    int startIndex = qMax(0, lines.size() - lastLines);
    return lines.mid(startIndex);
}
