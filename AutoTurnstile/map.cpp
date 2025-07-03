#include "map.h"
#include <QGraphicsPixmapItem>
#include <QScrollBar>
#include <QDebug>
#include <QFile>

Map::Map(QWidget *parent) : QGraphicsView(parent) {
    scene = new QGraphicsScene(this);
    setScene(scene);
    
    // 加载中国地图
    // 使用资源系统路径
    // 加载地图资源并验证
    QPixmap chinaMap;
    QImage image;
    //QFile file("D:\\astu\\Qt\\AutoTurnstile\\resources\\map\\CN_map.jpg");
    QFile file(":/resources/map/CN_map.jpg");
    if (file.open(QIODevice::ReadOnly)) {
        QByteArray data = file.readAll();
        image = QImage::fromData(data);
    }
    else
    {
         qDebug() << "图片加载失败，请检查路径和资源文件";
    }


    chinaMap = QPixmap::fromImage(image);
    //imageLabel->setPixmap();
    //chinaMap.load(":/resources/map/CN_map.jpg");
    if(chinaMap.isNull()) {
        qDebug() << "图片加载失败，请检查路径和资源文件";
        QGraphicsTextItem *errorText = scene->addText("地图加载失败");
        errorText->setDefaultTextColor(Qt::red);
        errorText->setPos(scene->width()/2 - 50, scene->height()/2 - 10);
    } else {
        QGraphicsPixmapItem *mapItem = scene->addPixmap(chinaMap);
        scene->setSceneRect(mapItem->boundingRect());
    }
    
    // 启用鼠标追踪
    setDragMode(ScrollHandDrag);
    setTransformationAnchor(AnchorUnderMouse);
    setResizeAnchor(AnchorUnderMouse);
}

void Map::wheelEvent(QWheelEvent *event) {
    // 缩放控制
    double factor = (event->angleDelta().y() > 0) ? 1.1 : 0.9;
    scale(factor, factor);
    
    // 更新标记位置
    for(auto &marker : markers) {
        QPointF geoPos = marker->data(0).toPointF();
        marker->setPos(geoToScene(geoPos));
    }
}

// 重写鼠标点击事件
void Map::mousePressEvent(QMouseEvent *event) {
    if(event->button() == Qt::LeftButton) {
        lastPanPoint = event->position();
        setCursor(Qt::ClosedHandCursor);
    }
    QGraphicsView::mousePressEvent(event);
}

// 重写鼠标移动事件
void Map::mouseMoveEvent(QMouseEvent *event) {
    if(event->buttons() & Qt::LeftButton) {
        QPointF delta = event->position() - lastPanPoint;
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
        lastPanPoint = event->position();
    }
    QGraphicsView::mouseMoveEvent(event);
}

QPointF Map::geoToScene(const QPointF &geoCoord) const {
    // 将经纬度转换为场景坐标
    qreal x = ((geoCoord.x() - 69.197) / geoRange.width()) * scene->width();
    qreal y = (1 - (geoCoord.y() - 2.984) / geoRange.height()) * scene->height();
    return QPointF(x, y);
}

void Map::addTurnstileMarker(const turnstile &ts) {
    // 创建闸机标记
    QGraphicsEllipseItem *marker = scene->addEllipse(-5, -5, 10, 10, 
        QPen(Qt::red), QBrush(Qt::darkRed));
    marker->setPos(geoToScene(QPointF(ts.longitude(), ts.latitude())));
    
    // 存储原始经纬度
    marker->setData(0, QPointF(ts.longitude(), ts.latitude()));
    markers.append(marker);
}
