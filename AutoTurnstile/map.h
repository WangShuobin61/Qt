#ifndef MAP_H
#define MAP_H

#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QLabel>
#include <QPixmap>
#include <QGraphicsView>
#include <QWheelEvent>
#include "turnstile.h"

class Map : public QGraphicsView {
    Q_OBJECT

public:
    explicit Map(QWidget *parent = nullptr);
    void addTurnstileMarker(const turnstile &ts);
    
protected:
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void centerWithRatioOffset(QGraphicsView* view, double xRatio, double yRatio);

private:
    QGraphicsScene *scene;
    QPointF lastPanPoint;
    QList<QGraphicsItem*> markers;
    const QSizeF geoRange = QSizeF(144.830 - 69.197, 54.917 - 2.984); // 经纬度范围
    QPointF geoToScene(const QPointF &geoCoord) const;
};

#endif // MAP_H
