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


class Map : public QGraphicsView {
    Q_OBJECT

public:
    explicit Map(QWidget *parent = nullptr);

    void addMarker_ts(const turnstile &ts);
    void addMarker(const QPointF &position);
    
    // 直接通过坐标添加闸机标记点的方法
    void addMarker_ts_direct(double x, double y, const QString &deviceName, const QString &deviceCode, bool isTestMarker = true);

protected:
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

private:
    QGraphicsScene *scene;
    QPointF lastPanPoint;
    QList<QGraphicsItem*> markers;
    QPointF sceneToPixel(const QPointF &scenePos) const;
    QList<QPair<QGraphicsItem*, QGraphicsTextItem*>> markerLabelMap;
};

extern Map& getGlobalMap();

#endif // MAP_H