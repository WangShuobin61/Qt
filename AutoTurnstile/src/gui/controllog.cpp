#include "controllog.h"
#include <QFile>
#include <QDir>
#include <QTextStream>
#include <QDateTime>
#include <QRegularExpression>
#include <QTextEdit>
#include <QScrollBar>

QMutex ControlLog::mutex;

void ControlLog::writeLog(const QString &writer, const QString &content, int importance) {
    QMutexLocker locker(&mutex);
    // 创建log目录（如果不存在）
    QDir logDir("log");
    if (!logDir.exists()) { logDir.mkpath("."); }
    // 准备文件路径
    QString filePath = "log/log.txt";
    QFile file(filePath);
    // 以追加模式打开文件，如果不存在则创建
    if (!file.open(QIODevice::Append | QIODevice::Text)) { return; }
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
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) { return QStringList(); }
    QTextStream in(&file);
    QStringList lines;
    while (!in.atEnd()) { lines.append(in.readLine()); }
    file.close();
    int startIndex = qMax(0, lines.size() - lastLines);
    return lines.mid(startIndex);
}

// 修剪日志文件，保留最后maxLines行，登录时调用
void ControlLog::trimLog(int maxLines) {
    QMutexLocker locker(&mutex);
    QString filePath = "log/log.txt";
    QFile file(filePath);
    // 检查文件是否存在
    if (!file.exists()) { return; }
    // 打开文件读取内容
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) { return; }
    QTextStream in(&file);
    QStringList lines;
    while (!in.atEnd()) { lines.append(in.readLine()); }
    file.close();
    // 检查是否需要修剪
    if (lines.size() <= maxLines) { return; }
    // 修剪文件，保留最后maxLines行
    int startIndex = lines.size() - maxLines;
    QStringList newLines = lines.mid(startIndex);
    // 重新写入文件
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) { return; }
    QTextStream out(&file);
    for (const QString &line : newLines) { out << line << "\n"; }
    file.close();
}

void ControlLog::onLogUpdated(const QStringList &logLines, QTextEdit *logTextEdit) {
    qDebug() << "onLogUpdated";
    QStringList formattedLines;
    QRegularExpression regex(R"(^\[(.*?)\]<([^/]+)/(\d+)>: (.*)$)");
    foreach (const QString &line, logLines) {
        QRegularExpressionMatch match = regex.match(line);
        if (match.hasMatch()) {
            QString time = match.captured(1);
            QString executor = match.captured(2);
            // 添加执行者文本替换逻辑
            if (executor == "system") {
                executor = "系统";
            } else if (executor == "[admin]") {
                executor = "用户";
            }
            QString priority = match.captured(3);
            QString message = match.captured(4);
            QString color;
            if (priority == "0")
                color = " #FFFFFF";
            else if (priority == "1")
                color = "rgb(224, 150, 53)";
            else if (priority == "2")
                color = " #FF4500";
            else
                color = "#FFFFFF"; // 默认白色

            QString html = QString("<span style='color:rgb(201, 243, 11)'>[%1]</span><span "
                                 "style='color: #87CEEB'>&lt;%2&gt;</span>: <span "
                                 "style='color:%3'>%4</span>")
                             .arg(time)
                             .arg(executor)
                             .arg(color)
                             .arg(message);
            formattedLines << html;
        } else {
            formattedLines << line;
        }
    }
    logTextEdit->setHtml(formattedLines.join("<br>"));
    logTextEdit->verticalScrollBar()->setValue(
        logTextEdit->verticalScrollBar()->maximum());
}