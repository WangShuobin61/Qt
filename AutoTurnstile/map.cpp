#include "map.h"
#include "widget.h"
#include <QGraphicsPixmapItem>
#include <QScrollBar>
#include <QDebug>
#include <QFile>
#include <QGraphicsView>

class Widget;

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
        qDebug() << "地图加载完成，场景尺寸：" << scene->width() << "x" << scene->height();
    }

    // 启用鼠标追踪
    setDragMode(ScrollHandDrag);
    setTransformationAnchor(AnchorUnderMouse);
    setResizeAnchor(AnchorUnderMouse);

    // addMarker(QPointF(50.54, 50.635));
    addMarker(QPointF(100, 100));
    addMarker(QPointF(500, 500));
    // addMarker(QPointF(1100.5, 2000.54));

}

void Map::updateMarkersPosition() {
    for(auto &marker : markers) {
        QPointF geoPos = marker->data(0).toPointF();
        marker->setPos(sceneToPixel(geoPos));
    }
}
void Map::updateMarkersPosition_ts() {
    for(auto &marker : markers_ts) {
        QPointF geoPos = marker->data(0).toPointF();
        marker->setPos(sceneToPixel(geoPos));
    }
}

void Map::addMarker_ts(const turnstile &ts) {
    qDebug() << "成员信息已传递:";
    QGraphicsEllipseItem *marker = scene->addEllipse(-15, -15, 30, 30, QPen(Qt::blue), QBrush(Qt::blue)); // 优化标记尺寸和颜色对比度
//作用：添加一个表示路口的椭圆形标记
    marker->setFlag(QGraphicsItem::ItemIgnoresTransformations);// 忽略视图变换
    QPointF position(ts.latitude(),ts.longitude());// 路口经纬度
    qDebug() << "X:"<<ts.latitude()<<"Y:"<<ts.longitude();
    if(position.x() < 0 || position.x() > scene->width() || position.y() < 0 || position.y() > scene->height()) {
        qWarning() << "坐标越界：" << position;
    } else {
        qDebug() << "坐标正常：" << position;}
    //addMarker(QPointF(ts.latitude(), ts.longitude()));
    addMarker(QPointF(500, 500));
    //marker->setZValue(10);//逻辑顶层
    //marker->setData(0, sceneToPixel(position));// 存储与图形项相关的自定义数据
    // marker->setData(0, sceneToPixel(QPointF(50, 1000)));
    // marker->setData(0, sceneToPixel(QPointF(500, 1000)));
    //marker->setPos(sceneToPixel(position)); //设置图形项在场景中的​​显示位置​
    // marker->setPos(sceneToPixel(QPointF(50, 1000)));
    // marker->setPos(sceneToPixel(QPointF(500, 1000)));
    // marker->setPos(sceneToPixel(QPointF(425, 1000)));
    //QPointF(50.54, 50.635)
    //marker->setCacheMode(QGraphicsItem::DeviceCoordinateCache); // 启用缓存，提高绘制性能
    //markers.append(marker);// 添加到标记列表

    // marker->setPos(QPointF(100, 100));
}

// 添加标记点
void Map::addMarker(const QPointF &position) {
    QGraphicsEllipseItem *marker = scene->addEllipse(-8, -8, 16, 16,QPen(Qt::red), QBrush(Qt::red));
    marker->setFlag(QGraphicsItem::ItemIgnoresTransformations);// 忽略视图变换
    qDebug() << "坐标匹配：" << position;
    marker->setData(0, position);// 位置数据
    //marker->setData(0, QPointF(500, 500));
    //marker->setPos(QPointF(500, 1000));
    //marker->setPos(sceneToPixel(QPointF(550, 1100)));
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
    //return QPointF(scenePos.x(), scene->height() - scenePos.y());
    return QPointF(scenePos.x(), scenePos.y());
}

Map& getGlobalMap() {
    static Map instance;
    return instance;
}
