#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    // QPushButton btn(this);
    // QPushButton btn2("按钮2",this);
    btn = new QPushButton(this);
    btn2 = new QPushButton("按钮2", this);

    btn2->move(20,100);
    btn->setText("史新超");
    btn->move(20,10);
    //w.setWindowIconText("你好，世界！");//当鼠标悬停于窗口图标上时，就会显示该文本；也可能会显示此文本。这个文本一般是对窗口内容的简要说明。
    btn2->resize(400,200);
    //QPushButton btn3("按钮3",&btn2);
    btn3 = new QPushButton("按钮3", btn2);
    btn3->resize(150,100);
    //QPushButton btn4("按钮4",&btn3);
    btn4 = new QPushButton("按钮4", btn3);
    setWindowTitle("你好，世界：");
    setFixedSize(800,600);
    QIcon ic(QString(":/new/prefix1/imgs/shi.png"));
    setWindowIcon(ic);

    lineEdit = new QLineEdit(this);
    lineEdit->move(110,12);
    lineEdit->setEchoMode(QLineEdit::Password);
    QFont font;
    font.setPixelSize(24);
    font.setBold(true);//加粗
    lineEdit->setFont(font);
    lineEdit2 = new QLineEdit(this);
    lineEdit2->move(110,46);
    lineEdit2->setFont(font);

    textEdit = new QTextEdit(this);
    textEdit->move(20,300);
    textEdit->resize(300,120);
    //信号与槽
    connect(btn,&QPushButton::clicked,this,&Widget::onPushButton);
    connect(this, &Widget::testSignal, this, &Widget::testSlote);


    btn->setStyleSheet(
        "QPushButton {"
        "    background-color: #007BFF; "
        "    color: white; "
        "    border: none; "
        "    border-radius: 5px; "
        "    padding: 10px 20px; "
        "    font-size: 16px; "
        "}"
        "QPushButton:hover {"
        "    background-color: #0056b3; "
        "    box-shadow: 0 0 5px rgba(0, 0, 0, 0.3); "
        "}"
        "QPushButton:pressed {"
        "    background-color: #003d80; "
        "    color: #ccc; "
        "}"
        );

    //btn->show();
    //btn2->show();
}

Widget::~Widget()
{
    delete ui;
}

void Widget::onPushButton(){
    textEdit->append("hello world");
    emit testSignal(QString("史！"));
}
void Widget::testSlote(QString s){
    QString currentText = lineEdit2->text();
    lineEdit2->setText(currentText + s);
}
