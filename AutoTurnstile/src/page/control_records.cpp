#include "control_records.h"
#include "manager.h"
#include <QCoreApplication>
#include <QDateTime>
#include <QDebug>
#include <algorithm>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSortFilterProxyModel>
#include <QTableWidget>
#include <QTextStream>
#include <QVBoxLayout>

ControlRecords::ControlRecords(Manager *parent)
    : QObject(parent), m_floatingWindow(nullptr), m_parentManager(parent),
      m_recordTable(nullptr) {}

ControlRecords::~ControlRecords() { closeControlRecordsWindow(); }

void ControlRecords::showControlRecordsWindow(QWidget *container) {
  // 如果悬浮窗口已存在，则先隐藏它
  if (m_floatingWindow) {
    closeControlRecordsWindow();
  }

  // 创建悬浮窗口，作为container的子窗口
  m_floatingWindow = new QGroupBox("管控记录", container);
  m_floatingWindow->setWindowFlags(Qt::FramelessWindowHint |
                                   Qt::WindowStaysOnTopHint);
  m_floatingWindow->setStyleSheet("QGroupBox {"
                                  "    background-color: rgba(24, 35, 79, 1); "
                                  "    border-radius: 5px; "
                                  "    border: 1px solid #2c3c76;"
                                  "    color: white;"
                                  "    font-size: 14px;"
                                  "    font-weight: bold;"
                                  "    padding: 10px;"
                                  "}");

  // 设置悬浮窗口的位置和大小
  QSize containerSize = container->size();
  m_floatingWindow->setGeometry(50, 50, containerSize.width() - 100,
                                containerSize.height() - 100);

  // 创建布局
  QVBoxLayout *mainLayout = new QVBoxLayout(m_floatingWindow);
  mainLayout->setSpacing(10);
  mainLayout->setContentsMargins(10, 10, 10, 10);

  // 创建标题标签
  QLabel *titleLabel = new QLabel("管控记录列表", m_floatingWindow);
  titleLabel->setStyleSheet(
      "color: white; font-size: 16px; font-weight: bold;");
  titleLabel->setAlignment(Qt::AlignCenter);
  mainLayout->addWidget(titleLabel);

  // 创建表格
  m_recordTable = new QTableWidget(m_floatingWindow);
  m_recordTable->setStyleSheet(
      "QTableWidget { background-color: rgba(30, 41, 59, 1); color: white; "
      "border: 1px solid #465691; }"
      "QHeaderView::section { background-color: #1e293b; color: white; border: "
      "1px solid #465691; }"
      "QTableWidget::item { border: 1px solid #465691; padding: 5px; }"
      "QTableWidget::item:selected { background-color: #3b82f6; color: white; "
      "}");

  // 设置表格列头
  QStringList headers = {"序号", "文件名", "时间", "记录数", "操作"};
  m_recordTable->setColumnCount(headers.size());
  m_recordTable->setHorizontalHeaderLabels(headers);

  // 设置表格属性
  m_recordTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
  m_recordTable->verticalHeader()->setVisible(false);
  m_recordTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
  m_recordTable->setSelectionBehavior(QAbstractItemView::SelectRows);

  mainLayout->addWidget(m_recordTable, 1); // 表格占主要空间

  // 创建按钮布局
  QHBoxLayout *buttonLayout = new QHBoxLayout;
  buttonLayout->setSpacing(10);

  // 添加关闭按钮
  QPushButton *closeButton = new QPushButton("关闭", m_floatingWindow);
  closeButton->setStyleSheet(
      "QPushButton { background-color: #ef4444; color: white; border: none; "
      "padding: 8px 15px; border-radius: 4px; }"
      "QPushButton:hover { background-color: #dc2626; }"
      "QPushButton:pressed { background-color: #b91c1c; }");
  connect(closeButton, &QPushButton::clicked, this,
          &ControlRecords::closeControlRecordsWindow);

  // 添加刷新按钮
  QPushButton *refreshButton = new QPushButton("刷新", m_floatingWindow);
  refreshButton->setStyleSheet(
      "QPushButton { background-color: #3b82f6; color: white; border: none; "
      "padding: 8px 15px; border-radius: 4px; }"
      "QPushButton:hover { background-color: #2563eb; }"
      "QPushButton:pressed { background-color: #1d4ed8; }");
  connect(refreshButton, &QPushButton::clicked, this,
          &ControlRecords::refreshTableContent);

  buttonLayout->addStretch(1);
  buttonLayout->addWidget(refreshButton);
  buttonLayout->addWidget(closeButton);

  mainLayout->addLayout(buttonLayout);

  // 显示悬浮窗口
  m_floatingWindow->show();
  qDebug() << "管控记录窗口已显示";

  // 初始化表格内容
  refreshTableContent();
}

void ControlRecords::closeControlRecordsWindow() {
  if (m_floatingWindow) {
    m_floatingWindow->deleteLater();
    m_floatingWindow = nullptr;
    m_recordTable = nullptr;
    qDebug() << "管控记录窗口已关闭";
  }
}

void ControlRecords::refreshTableContent() {
  if (!m_recordTable) {
    qDebug() << "错误：表格指针为空，无法刷新内容";
    return;
  }

  // 清空表格
  m_recordTable->clearContents();
  m_recordTable->setRowCount(0);

  // 获取应用程序当前目录
  QString appDir = QCoreApplication::applicationDirPath();
  QString logDirPath = appDir + "/log";

  QDir logDir(logDirPath);
  if (!logDir.exists()) {
    qDebug() << "警告：日志文件夹不存在：" << logDirPath;
    return;
  }

  // 获取所有日志文件
  QStringList nameFilters;
  nameFilters << "*_log.txt";
  QStringList logFiles = logDir.entryList(nameFilters, QDir::Files);
  
  // 按文件名中的日期从早到晚排序
  std::sort(logFiles.begin(), logFiles.end(), [](const QString &a, const QString &b) {
      // 提取日期部分 YYYY_MM_DD
      QString dateA = a.left(10);
      QString dateB = b.left(10);
      // 转换为可比较的格式
      QDate qDateA = QDate::fromString(dateA, "yyyy_MM_dd");
      QDate qDateB = QDate::fromString(dateB, "yyyy_MM_dd");
      // 从早到晚排序
      return qDateA > qDateB;
  });

  // 遍历日志文件并显示到表格
  int row = 0;
  for (const QString &fileName : logFiles) {
    // 从文件名中提取日期
    QString dateStr = fileName.left(10); // 提取 YYYY_MM_DD 部分

    // 转换日期格式为 YYYY年MM月DD日
    QString formattedDate = dateStr;
    formattedDate.replace(4, 1, "年");
    formattedDate.replace(7, 1, "月");
    formattedDate.append("日");

    // 获取文件完整路径
    QString filePath = logDirPath + "/" + fileName;

    // 获取文件行数
    int lineCount = getFileLineCount(filePath);

    // 添加新行
    m_recordTable->insertRow(row);

    // 设置单元格内容
    m_recordTable->setItem(
        row, 0, new QTableWidgetItem(QString::number(row + 1)));    // 序号
    m_recordTable->setItem(row, 1, new QTableWidgetItem(fileName)); // 文件名
    m_recordTable->setItem(row, 2, new QTableWidgetItem(formattedDate)); // 时间
    m_recordTable->setItem(
        row, 3, new QTableWidgetItem(QString::number(lineCount))); // 记录数

    // 创建操作按钮
    QWidget *actionWidget = new QWidget();
    QHBoxLayout *actionLayout = new QHBoxLayout(actionWidget);
    actionLayout->setContentsMargins(5, 0, 5, 0);

    // 预览按钮
    QPushButton *previewBtn = new QPushButton("文件预览");
    previewBtn->setStyleSheet(
        "QPushButton { background-color: #3b82f6; color: white; border: none; "
        "padding: 4px 8px; border-radius: 3px; font-size: 12px; }"
        "QPushButton:hover { background-color: #2563eb; }");
    connect(previewBtn, &QPushButton::clicked, [=]() {
      qDebug() << "预览文件：" << fileName;
      // 预览功能实现
      QMessageBox::information(nullptr, "预览",
                               "文件预览功能待实现：" + fileName);
    });

    // 删除按钮
    QPushButton *deleteBtn = new QPushButton("删除文件");
    deleteBtn->setStyleSheet(
        "QPushButton { background-color: #ef4444; color: white; border: none; "
        "padding: 4px 8px; border-radius: 3px; font-size: 12px; }"
        "QPushButton:hover { background-color: #dc2626; }");
    connect(deleteBtn, &QPushButton::clicked, [=]() {
      qDebug() << "删除文件：" << fileName;
      QMessageBox::StandardButton reply;
      reply = QMessageBox::question(nullptr, "确认删除",
                                    "确定要删除日志文件 " + fileName + " 吗？",
                                    QMessageBox::Yes | QMessageBox::No);

      if (reply == QMessageBox::Yes) {
        QFile file(filePath);
        if (file.remove()) {
          qDebug() << "文件已删除：" << fileName;
          QMessageBox::information(nullptr, "删除成功", "日志文件已成功删除");
          // 使用this调用refreshTableContent
          this->refreshTableContent(); // 刷新表格
        } else {
          qDebug() << "文件删除失败：" << fileName;
          QMessageBox::warning(nullptr, "删除失败",
                               "无法删除日志文件：" + file.errorString());
        }
      }
    });

    // 导出按钮
    QPushButton *exportBtn = new QPushButton("导出为Excel");
    exportBtn->setStyleSheet(
        "QPushButton { background-color: #10b981; color: white; border: none; "
        "padding: 4px 8px; border-radius: 3px; font-size: 12px; }"
        "QPushButton:hover { background-color: #059669; }");
    connect(exportBtn, &QPushButton::clicked, [=]() {
      qDebug() << "导出文件：" << fileName;
      // 导出功能实现
      QMessageBox::information(nullptr, "导出",
                               "文件导出功能待实现：" + fileName);
    });

    // 添加按钮到布局
    actionLayout->addWidget(previewBtn);
    actionLayout->addWidget(deleteBtn);
    actionLayout->addWidget(exportBtn);

    // 设置操作列的单元格
    m_recordTable->setCellWidget(row, 4, actionWidget);

    // 设置行高
    m_recordTable->setRowHeight(row, 40);

    row++;
  }

  // 如果没有日志文件，显示提示信息
  if (logFiles.isEmpty()) {
    QTableWidgetItem *emptyItem = new QTableWidgetItem("暂无日志文件");
    emptyItem->setTextAlignment(Qt::AlignCenter);
    m_recordTable->insertRow(0);
    m_recordTable->setItem(0, 0, emptyItem);
    m_recordTable->setSpan(0, 0, 1, 5); // 合并所有列
  }
}

int ControlRecords::getFileLineCount(const QString &filePath) {
  QFile file(filePath);
  if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    qDebug() << "无法打开文件：" << filePath << " 错误：" << file.errorString();
    return 0;
  }

  QTextStream in(&file);
  int lineCount = 0;
  while (!in.atEnd()) {
    in.readLine();
    lineCount++;
  }

  file.close();
  return lineCount;
}