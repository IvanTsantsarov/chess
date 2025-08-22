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


DraggableRect::DraggableRect(const QString &txt) : QGraphicsSimpleTextItem(txt) {
    setFlag(QGraphicsItem::ItemIsMovable);

    enablePicking(true);

    // Optional: allow selection with mouse (eith dashed line)
    //setFlag(QGraphicsItem::ItemIsSelectable, false);

    // hide dashed line
    //setFlag(QGraphicsItem::ItemIsFocusable, false);

}

QPointF DraggableRect::center()
{
    return boundingRect().center();
}

void DraggableRect::enablePicking(bool is)
{
    // Make it draggable
    setFlag(QGraphicsItem::ItemIsMovable, is);
}
