#include "map.h"
//#include "widget.h"
#include <QDebug>

class Widget;

Map::Map(QWidget *parent) : QGraphicsView(parent) {
    scene = new QGraphicsScene(this);
    setScene(scene);

    // 加载中国地图
    // 使用资源系统路径
    // 加载地图资源并验证
    QPixmap chinaMap;
    
    // 修复图片路径拼写错误：chaungshu -> changshu
    if(chinaMap.load(":/resources/map/changshu_202503.jpg")) {
        QGraphicsPixmapItem *mapItem = scene->addPixmap(chinaMap);
        scene->setSceneRect(mapItem->boundingRect());
        this->centerOn(scene->sceneRect().center());  // 默认居中设置
        qDebug() << "地图加载完成，场景尺寸：" << scene->width() << "x" << scene->height();
    } else {
        qDebug() << "图片加载失败，请检查路径和资源文件";
        QGraphicsTextItem *errorText = scene->addText("地图加载失败");
        errorText->setDefaultTextColor(Qt::red);
        errorText->setPos(scene->width()/2 - 50, scene->height()/2 - 10);
    }

    // 启用鼠标追踪
    setDragMode(ScrollHandDrag);
    setTransformationAnchor(AnchorUnderMouse);
    setResizeAnchor(AnchorUnderMouse);

}

//鼠标滚轮事件
void Map::wheelEvent(QWheelEvent *event) {
    // 缩放控制
    double factor = (event->angleDelta().y() > 0) ? 1.1 : 0.9;
    scale(factor, factor);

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
    //return QPointF(scenePos.x(), scenePos.y());
}

Map& getGlobalMap() {
    static Map instance;
    return instance;
}
