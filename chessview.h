#ifndef CHESSVIEW_H
#define CHESSVIEW_H

#include <QGraphicsView>

class ChessView : public QGraphicsView
{
public:
    ChessView(QGraphicsScene *scene, QWidget *parent = nullptr);
};

#endif // CHESSVIEW_H
