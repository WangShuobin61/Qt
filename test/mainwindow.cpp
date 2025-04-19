#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
using namespace cv;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // 修正1：路径添加双引号，使用标准正斜杠
    Mat image = imread("D:/Game/asd.png", 1);
    // 修正2：使用英文双引号替代中文引号
    namedWindow("Display window", WINDOW_AUTOSIZE);
    imshow("Display window", image);
}

MainWindow::~MainWindow()
{
    delete ui;
}
