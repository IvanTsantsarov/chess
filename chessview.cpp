#include "chessview.h"

ChessView::ChessView(QGraphicsScene *scene, QWidget *parent) :
    QGraphicsView(scene, parent){
    setVisible(true);
}
