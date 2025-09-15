#ifndef CONTROL_RECORDS_H
#define CONTROL_RECORDS_H

#include <QObject>
#include <QGroupBox>
#include <QWidget>
#include <QTableWidget>
#include <QMainWindow>
#include <QGuiApplication>

class Manager;

class ControlRecords : public QObject
{
    Q_OBJECT

public:
    explicit ControlRecords(Manager *parent = nullptr);
    ~ControlRecords();

    // 显示管控记录窗口
    void showControlRecordsWindow(QWidget *container);
    // 关闭管控记录窗口
    void closeControlRecordsWindow();

private:
    QGroupBox *m_floatingWindow; // 悬浮窗口
    QMainWindow *m_previewWindow;  // 日志预览窗口
    Manager *m_parentManager;    // 父窗口指针
    QTableWidget *m_recordTable; // 记录表格指针
    
    // 刷新表格内容
    void refreshTableContent();
    // 获取文件行数
    int getFileLineCount(const QString &filePath);
    // 显示日志预览窗口
    void showLogPreviewWindow(QWidget *container, const QString &fileName, const QString &date);
};

#endif // CONTROL_RECORDS_H