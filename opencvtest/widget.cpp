#include "widget.h"
#include "ui_widget.h"
#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
using namespace cv;

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    
    // 修正1：使用标准路径格式
    Mat image = imread("D:/Game/asd.png", 1);
    
    // 修正2：使用英文双引号
    namedWindow("Display window", WINDOW_AUTOSIZE);
    imshow("Display window", image);
}

Widget::~Widget()
{
    delete ui;
}