#ifndef DRAGGABLERECT_H
#define DRAGGABLERECT_H

#include <QObject>
#include <QGraphicsSimpleTextItem>

class QGraphicsSceneMouseEvent;

class DraggableRect : public QObject, public QGraphicsSimpleTextItem
{
    Q_OBJECT
    Q_PROPERTY(QPointF pos READ pos WRITE setPos)
public:
    DraggableRect(const QString& txt);

    QPointF center();

    QPointF pos() const { return QGraphicsSimpleTextItem::pos(); }
    void setPos(const QPointF &p) { QGraphicsSimpleTextItem::setPos(p); }

    void enablePicking(bool is);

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
