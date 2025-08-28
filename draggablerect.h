#ifndef DRAGGABLERECT_H
#define DRAGGABLERECT_H

#include <QGraphicsSvgItem>

class QGraphicsSceneMouseEvent;

class DraggableRect : public QGraphicsSvgItem
{
    Q_OBJECT
    Q_PROPERTY(QPointF pos READ pos WRITE setPos)
    QString mPath;
public:
    DraggableRect(const QString& imagePath);

    QPointF center();

    QPointF pos() const { return QGraphicsSvgItem::pos(); }
    void setPos(const QPointF &p) { QGraphicsSvgItem::setPos(p); }

    void enablePicking(bool is);

    const QString& imagePath(){ return mPath; };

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
