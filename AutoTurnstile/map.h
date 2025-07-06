#ifndef MAP_H
#define MAP_H

#include "turnstile.h"
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QLabel>
#include <QPixmap>
#include <QGraphicsView>
#include <QWheelEvent>
#include <QGraphicsItem>


class Map : public QGraphicsView {
    Q_OBJECT

public:
    explicit Map(QWidget *parent = nullptr);
    // 添加测试标记调用保留在.cpp文件
    // void addTurnstileMarker(const turnstile &ts);

    void updateMarkersPosition();
    void onDeviceLoaded(double x, double y);
    void addMarker(const QPointF &position);
    void addMarker_ts(const turnstile &ts);
    
protected:
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    //void centerWithRatioOffset(QGraphicsView* view, double xRatio, double yRatio);

private:
    QGraphicsScene *scene;
    QPointF lastPanPoint;
    QList<QGraphicsItem*> markers;
    QPointF sceneToPixel(const QPointF &scenePos) const;
};

#endif // MAP_H
