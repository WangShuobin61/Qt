#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "HCNetSDK.h"
#include <plaympeg4.h>
#include <DecodeCardSdk.h>
#include <datatype.h>
#include "mvcamera.h"
#include "QPushButton"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    //显示父类窗口mainwindow
    ui->setupUi(this);
    //this->setWindowIcon(QIcon(":/res/hkc.png"));
    //:/res/4.png
    this->setWindowIcon(QIcon(":/res/4.png"));
    HASCamera::GetInstance()->login("192.168.1.65",8000,"admin","BJjywz12.3");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btn_start_clicked()
{
    HASCamera::GetInstance()->startPlay(0,ui->widget->winId());
    //HASCamera::startPlay(0,ui->widget->winId());
}

void MainWindow::on_btn_close_clicked()
{
    close();
}

void MainWindow::on_btn_max_clicked()
{
    showMaximized();
}

void MainWindow::on_btn_min_clicked()
{
    showMinimized();
}

void MainWindow::on_btn_normal_clicked()
{
    showNormal();
}

void MainWindow::on_btn_stop_clicked()
{
    HASCamera::GetInstance()->stopPlay();
}
