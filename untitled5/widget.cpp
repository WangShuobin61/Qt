#include "widget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QCheckBox>
#include <QTextEdit>
#include <QLineEdit>
#include <QStringList>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("串口调试助手");
    QStringList COMid;
    COMid << "COM6" << "COM8" << "COM11";
    QStringList BaudRateList;
    BaudRateList << "9600" << "14400" << "19200" << "38400"
                 << "56000" << "57600" << "115200" << "128000";
    QStringList Check;
    Check << "NONE" << "ODD" << "EVEN" << "MARK" << "SPACE";
    QStringList DAta;
    DAta << "5" << "6" << "7" << "8";
    QStringList STop;
    STop << "1" << "1.5" << "2";
    QGroupBox *portGroup = new QGroupBox("串口设置");
    QGridLayout *portLayout = new QGridLayout();
    QComboBox *BaudRate = new QComboBox(this);
    QComboBox *COMIDBOX = new QComboBox(this);
    QComboBox *CheckBox = new QComboBox(this);
    QComboBox *DAtaBox = new QComboBox(this);
    QComboBox *StopBox = new QComboBox(this);

    BaudRate->addItems(BaudRateList);
    COMIDBOX->addItems(COMid);
    CheckBox->addItems(Check);
    DAtaBox->addItems(DAta);
    StopBox->addItems(STop);

    portLayout->addWidget(new QLabel("串口号"), 0, 0);
    portLayout->addWidget(COMIDBOX, 0, 1);
    portLayout->addWidget(new QLabel("波特率"), 1, 0);
    portLayout->addWidget(BaudRate, 1, 1);
    portLayout->addWidget(new QLabel("校验位"), 2, 0);
    portLayout->addWidget(CheckBox, 2, 1);
    portLayout->addWidget(new QLabel("数据位"), 3, 0);
    portLayout->addWidget(DAtaBox, 3, 1);
    portLayout->addWidget(new QLabel("停止位"), 4, 0);
    portLayout->addWidget(StopBox, 4, 1);
    QPushButton *openBtn = new QPushButton("打开");
    portLayout->addWidget(openBtn, 5, 0, 1, 2);
    portGroup->setLayout(portLayout);
    QGroupBox *recvGroup = new QGroupBox("接收区设置");
    QVBoxLayout *recvLayout = new QVBoxLayout();
    recvLayout->addWidget(new QCheckBox("接收转向文件"));
    recvLayout->addWidget(new QCheckBox("显示接收时间"));
    recvLayout->addWidget(new QCheckBox("十六进制显示"));
    recvLayout->addWidget(new QCheckBox("暂停接收显示"));
    recvGroup->setLayout(recvLayout);
    QGroupBox *sendGroup = new QGroupBox("发送区设置");
    QVBoxLayout *sendLayout = new QVBoxLayout();
    sendLayout->addWidget(new QCheckBox("启用文件数据源"));
    sendLayout->addWidget(new QCheckBox("自动发送附加位"));
    sendLayout->addWidget(new QCheckBox("发送后自动清空"));
    sendLayout->addWidget(new QCheckBox("十六进制发送"));
    sendLayout->addWidget(new QCheckBox("根据流控发送"));
    QHBoxLayout *intervalLayout = new QHBoxLayout();
    intervalLayout->addWidget(new QLabel("发送间隔"));
    intervalLayout->addWidget(new QLineEdit("1000"));
    intervalLayout->addWidget(new QLabel("毫秒"));
    sendLayout->addLayout(intervalLayout);
    sendGroup->setLayout(sendLayout);
    recvText = new QTextEdit(this);
    recvText->setPlaceholderText("串口数据接收");
    QHBoxLayout *bottomLayout = new QHBoxLayout();
    SendLineEDit = new QLineEdit(this);
    SendLineEDit->setPlaceholderText("发送数据");
    bottomLayout->addWidget(SendLineEDit);

    QPushButton *send = new QPushButton("发送", this);
    bottomLayout->addWidget(send);
    QObject::connect(send, &QPushButton::clicked, this, &Widget::UpdateArea);
    QVBoxLayout *leftLayout = new QVBoxLayout();
    leftLayout->addWidget(portGroup);
    leftLayout->addWidget(recvGroup);
    leftLayout->addWidget(sendGroup);
    QVBoxLayout *rightLayout = new QVBoxLayout();
    rightLayout->addWidget(recvText);
    rightLayout->addLayout(bottomLayout);
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addLayout(rightLayout, 3);
}

Widget::~Widget() {}

void Widget::UpdateArea()
{
    QString text = SendLineEDit->text();
    recvText->append("已发送：" + text);
}


