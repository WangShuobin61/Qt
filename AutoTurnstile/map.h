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
    QPointF sceneToPixel(const QPointF &scenePos) const;
};

#endif // MAP_H
