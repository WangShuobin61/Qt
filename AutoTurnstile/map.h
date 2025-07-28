#ifndef MAP_H
#define MAP_H

#include "turnstile.h"
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QLabel>
#include <QPixmap>
#include <QWheelEvent>
#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QList>
#include <QPair>
#include <QEvent> // 添加事件处理头文件
#include <QScrollBar>
#include <QFile>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>


class Map : public QGraphicsView {
    Q_OBJECT

public:
    explicit Map(QWidget *parent = nullptr);
    // 添加测试标记调用保留在.cpp文件
    // void addTurnstileMarker(const turnstile &ts);

    void updateMarkersPosition();
    void updateMarkersPosition_ts();
    //void onDeviceLoaded(double x, double y);
    void addMarker_ts(const turnstile &ts);
    void addMarker(const QPointF &position);

protected:
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    //bool eventFilter(QObject* watched, QEvent* event) override;
    //void centerWithRatioOffset(QGraphicsView* view, double xRatio, double yRatio);

private:
    QGraphicsScene *scene;
    QPointF lastPanPoint;
    QList<QGraphicsItem*> markers;
    //QList<QGraphicsItem*> markers_ts;
    //QList<QGraphicsEllipseItem*> markers;
    QPointF sceneToPixel(const QPointF &scenePos) const;
    QList<QPair<QGraphicsItem*, QGraphicsTextItem*>> markerLabelMap;
};

extern Map& getGlobalMap();

#endif // MAP_H
