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

    img = imread("D:/Apps/orl_faces/s42/1.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中

    img = imread("D:/Apps/orl_faces/s43/1.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s43/2.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s43/3.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s43/4.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s43/5.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s43/6.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s43/7.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 到images中
    img = imread("D:/Apps/orl_faces/s43/8.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s43/9.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中
    img = imread("D:/Apps/orl_faces/s43/10.jpg", IMREAD_GRAYSCALE );
    images.push_back(img); // 将图片 添加到images中

    vector<int> labels;


    labels.push_back(41);
    labels.push_back(41);
    labels.push_back(41);
    labels.push_back(41);
    labels.push_back(41);
    labels.push_back(41);
    labels.push_back(41);
    labels.push_back(41);
    labels.push_back(41);
    labels.push_back(41);

    labels.push_back(42);

    labels.push_back(42);
    labels.push_back(43);
    labels.push_back(43);
    labels.push_back(43);
    labels.push_back(43);
    labels.push_back(43);
    labels.push_back(43);
    labels.push_back(43);
    labels.push_back(43);
    labels.push_back(43);

    cv::Ptr<cv::face::EigenFaceRecognizer> model = cv::face::EigenFaceRecognizer::create();
    model->train(images, labels);
    model->save("MyFacePCAModel.xml");

}

