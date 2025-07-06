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
    QFile file(":/resources/map/CN_map_low.jpg");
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
        this->centerOn(scene->sceneRect().center());  // 默认居中设置
    }

    // 启用鼠标追踪
    setDragMode(ScrollHandDrag);
    setTransformationAnchor(AnchorUnderMouse);
    setResizeAnchor(AnchorUnderMouse);

    addMarker(QPointF(50, 50));
    addMarker(QPointF(4000, 200));
    addMarker(QPointF(1100, 2000));
}

void Map::updateMarkersPosition() {
    for(auto &marker : markers) {
        QPointF geoPos = marker->data(0).toPointF();
        marker->setPos(sceneToPixel(geoPos));
    }
}

//添加标记点
void Map::addMarker(const QPointF &position) {
    QGraphicsEllipseItem *marker = scene->addEllipse(-8, -8, 16, 16, 
        QPen(Qt::red), QBrush(Qt::red));
    marker->setFlag(QGraphicsItem::ItemIgnoresTransformations);// 忽略视图变换
    marker->setData(0, position);// 位置数据
    marker->setPos(sceneToPixel(position));// 位置
    markers.append(marker); // 标记列表
 }

void Map::wheelEvent(QWheelEvent *event) {
    // 缩放控制
    double factor = (event->angleDelta().y() > 0) ? 1.1 : 0.9;
    scale(factor, factor);

    // 更新标记位置
    updateMarkersPosition();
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

QPointF Map::sceneToPixel(const QPointF &scenePos) const {
    // 直接使用场景坐标作为像素坐标（原点在左下角）
    return QPointF(scenePos.x(), scene->height() - scenePos.y());
}

