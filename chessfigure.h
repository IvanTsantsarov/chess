#ifndef CHESSFIGURE_H
#define CHESSFIGURE_H

#include <QString>
#include <QList>
#include "chesselement.h"
#include "draggablerect.h"
#include "chessdefines.h"

class ChessSquare;
class QPropertyAnimation;

#define FIGURE_TYPES_COUNT 6

typedef QList<ChessSquare*> ChessPositions;


class ChessFigure: public ChessElement, public DraggableRect
{

private:
    ChessSquare* mSquare = nullptr;

protected:
    FigureRole mType;
    int mIndex = 0;

    void availablePositionsIncremental(ChessPositions& positions, int dx, int dy);
    void availableDiagonals(ChessPositions& positions);
    void availableStraights(ChessPositions& positions);
    ChessPositions mAvailablePositions;

    void availablePositionsChangeStatus();

public:
    ChessFigure(ChessBoard *b, FigureRole t, bool isW, int i = 0 );
    void update();
    inline ChessSquare* square(){ return mSquare; }
    inline QChar abbrColor() { return mIsWhite ? 'W' : 'B'; }

    void settle(ChessSquare* onSquare);
    void exit();

    inline bool playing(){ return nullptr != mSquare;}
    inline bool isEnemy( ChessFigure* f){ return f->isWhite() != isWhite(); }

    virtual int updateAvailablePositions(bool showOnTheBoard = true) = 0;
    void clearAvailabePositions();


    inline bool hasAvailablePositions(){return mAvailablePositions.length() > 0; }
    ChessSquare* closestAvailableSquare(ChessSquare* toSquare);
    ChessSquare* closestAvailableSquare(const QPointF &toPoint);
    ChessSquare* randomAvailablePosition();

    inline bool isOnAvailablePositionsList(ChessSquare* toSquare) {
        return mAvailablePositions.contains(toSquare);
    }

    QPropertyAnimation* animateToPosition(QPointF pt);
    void zUp(bool is = true);

    inline bool isKing(){ return mType == FigureRole::King; }
};

#endif // CHESSFIGURE_H
