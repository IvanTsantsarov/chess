#include <QGraphicsSceneMouseEvent>
#include "draggablerect.h"

void DraggableRect::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    emit dragStarted(this, event->scenePos());
    QGraphicsSvgItem::mousePressEvent(event);
}

void DraggableRect::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    emit dragMoving(this, event->scenePos());
    QGraphicsSvgItem::mouseMoveEvent(event);
}

void DraggableRect::mouseReleaseEvent(QGraphicsSceneMouseEvent *event) {
    emit dragEnded(this, event->scenePos());
    QGraphicsSvgItem::mouseReleaseEvent(event);
}


DraggableRect::DraggableRect(const QString &imagePath)
    : QGraphicsSvgItem(imagePath)
{
    mPath = imagePath;
    setFlag(QGraphicsItem::ItemIsMovable);

    enablePicking(true);
    setVisible(true);
    setTransform(QTransform::fromScale(1, 1));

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
