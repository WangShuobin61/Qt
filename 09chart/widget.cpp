#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    
    //创建图表对象
    chart = new QChart();
    chartView = new QChartView(chart, this); // 初始化 QChartView
    vBoxLayout = new QVBoxLayout(this); // 初始化垂直布局

    //折线图
    QSplineSeries *series = new QSplineSeries();
    series->append(0, 6);
    series->append(2, 4);
    series->append(3, 8);
    series->append(4, 6);
    series->append(5, 7);
    series->append(6, 5);
    series->append(7, 4);
    series->append(8, 6);
    series->append(9, 8);
    series->append(10, 5);
    series->setName("数值变化");// 设置折线图名称，修正为 series
    series->setColor(Qt::blue);// 设置折线图颜色，修正为 series
    series->setVisible(true);// 设置折线图可见，修正为 series
    chart->addSeries(series);// 将折线图添加到图表中
    chart->setTitle("折线图");// 设置图表标题
    chart->createDefaultAxes();// 创建默认的坐标轴

    // 修改获取坐标轴的方式
    // 添加绿色折线
    QLineSeries *newSeries = new QLineSeries();
    newSeries->append(0, 3);
    newSeries->append(2, 5);
    newSeries->append(3, 2);
    newSeries->append(4, 7);
    newSeries->append(5, 4);
    newSeries->append(6, 9);
    newSeries->append(7, 6);
    newSeries->append(8, 3);
    newSeries->append(9, 5);
    newSeries->append(10, 7);
    newSeries->setName("新增数据");
    newSeries->setColor(Qt::green);
    chart->addSeries(newSeries);

    // 调整坐标轴范围
    if (!chart->axes(Qt::Horizontal).isEmpty()) {
        chart->axes(Qt::Horizontal).first()->setRange(0, 10);
    }
    if (!chart->axes(Qt::Vertical).isEmpty()) {
        chart->axes(Qt::Vertical).first()->setRange(0, 12);
    }
    chart->createDefaultAxes();

    chartView->setChart(chart);// 将图表添加到 QChartView 中，修正为 chartView
    chartView->setRenderHint(QPainter::Antialiasing); // 启用抗锯齿渲染
    vBoxLayout->addWidget(chartView);// 将 QChartView 添加到垂直布局中，修正为 vBoxLayout

}

Widget::~Widget()
{
    delete ui;
}
