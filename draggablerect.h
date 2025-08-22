#ifndef DRAGGABLERECT_H
#define DRAGGABLERECT_H

#include <QObject>
#include <QGraphicsSimpleTextItem>

class QGraphicsSceneMouseEvent;

class DraggableRect : public QObject, public QGraphicsSimpleTextItem
{
    Q_OBJECT
public:
    DraggableRect(const QString& txt) : QGraphicsSimpleTextItem(txt) {
        setFlag(QGraphicsItem::ItemIsMovable);

        // Make it draggable
        setFlag(QGraphicsItem::ItemIsMovable, true);

        // Optional: allow selection with mouse (eith dashed line)
        //setFlag(QGraphicsItem::ItemIsSelectable, false);

        // hide dashed line
        //setFlag(QGraphicsItem::ItemIsFocusable, false);

    }

signals:
    void dragStarted(DraggableRect* obj, QPointF pos);
    void dragMoving(DraggableRect* obj, QPointF pos);
    void dragEnded(DraggableRect* obj, QPointF pos);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;
};
#endif // DRAGGABLERECT_H
