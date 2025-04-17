#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>

// Qt 控件类前向声明（减少头文件依赖）
class QComboBox;
class QLabel;
class QPushButton;
class QCheckBox;
class QTextEdit;
class QLineEdit;

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void UpdateArea();
signals:
    void MidSignal();
    void sendSignal(const QString &s);
private:
    QComboBox *BaudRate;
    QStringList BaudRateList;
    QComboBox *CheckBox;
    QComboBox *DAtaBox;
    QPushButton *send;
    QTextEdit *recvText;
    QLineEdit *SendLineEDit;
};

#endif // WIDGET_H

