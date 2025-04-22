#include "mainwindow.h"
#include "ui_mainwindow.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    std::vector<Mat> images;
    Mat img;
    img = imread("D:/Apps/orl_faces/s1/1.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s1/2.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s1/3.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s1/4.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s1/5.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s1/6.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s1/7.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s1/8.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s1/9.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s1/10.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中

    img = imread("D:/Apps/orl_faces/s2/1.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s2/2.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s2/3.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s2/4.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s2/5.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s2/6.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s2/7.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s2/8.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s2/9.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s2/10.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中

    img = imread("D:/Apps/orl_faces/s3/1.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s3/2.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s3/3.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s3/4.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s3/5.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s3/6.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s3/7.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s3/8.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s3/9.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s3/10.pgm", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中


    img = imread("D:/Apps/orl_faces/s41/1.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s41/2.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s41/3.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s41/4.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s41/5.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s41/6.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s41/7.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s41/8.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s41/9.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s41/10.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中


    vector<int> labels;
    labels.push_back(0);
    labels.push_back(0);
    labels.push_back(0);
    labels.push_back(0);
    labels.push_back(0);
    labels.push_back(0);
    labels.push_back(0);
    labels.push_back(0);
    labels.push_back(0);
    labels.push_back(0);

    labels.push_back(1);
    labels.push_back(1);
    labels.push_back(1);
    labels.push_back(1);
    labels.push_back(1);
    labels.push_back(1);
    labels.push_back(1);
    labels.push_back(1);
    labels.push_back(1);
    labels.push_back(1);

    labels.push_back(2);
    labels.push_back(2);
    labels.push_back(2);
    labels.push_back(2);
    labels.push_back(2);
    labels.push_back(2);
    labels.push_back(2);
    labels.push_back(2);
    labels.push_back(2);
    labels.push_back(2);

    labels.push_back(3);
    labels.push_back(3);
    labels.push_back(3);
    labels.push_back(3);
    labels.push_back(3);
    labels.push_back(3);
    labels.push_back(3);
    labels.push_back(3);
    labels.push_back(3);
    labels.push_back(3);

    cv::Ptr<cv::face::EigenFaceRecognizer> model = cv::face::EigenFaceRecognizer::create();
    model->train(images, labels);
    model->save("MyFacePCAModel.xml");
}

