#include "widget.h"
#include "ui_widget.h"
#include<QApplication>
#include "core.hpp"
#include "face.hpp"
#include "opencv.hpp"
#include <vector>
using namespace cv;
using namespace std;
using namespace cv::face;
Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    Mat img = imread("D:/小米云盘/图片/75a70bc2324d56e0055aefb8812b18a3.png",1);
    namedWindow("image");
    imshow("image",img);
    waitKey(0);
}

Widget::~Widget()
{
    delete ui;
}

