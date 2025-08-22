#include <QGraphicsSceneMouseEvent>
#include "draggablerect.h"

void DraggableRect::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    emit dragStarted(this, event->scenePos());
    QGraphicsSimpleTextItem::mousePressEvent(event);
}

void DraggableRect::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    emit dragMoving(this, event->scenePos());
    QGraphicsSimpleTextItem::mouseMoveEvent(event);
}

void DraggableRect::mouseReleaseEvent(QGraphicsSceneMouseEvent *event) {
    emit dragEnded(this, event->scenePos());
    QGraphicsSimpleTextItem::mouseReleaseEvent(event);
}
