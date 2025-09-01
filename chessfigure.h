#ifndef CHESSFIGURE_H
#define CHESSFIGURE_H

#include <QString>
#include <QList>
#include "chesselement.h"
#include "draggablerect.h"
#include "chessdefines.h"
#include "logic.h"

class ChessSquare;
class QPropertyAnimation;

#define FIGURE_TYPES_COUNT 6

typedef QList<ChessSquare*> ChessPositions;


class ChessFigure: public ChessElement, public DraggableRect
{

private:
    ChessSquare* mSquare = nullptr;
    ChessSquare* mSquarePrev = nullptr;

protected:
    FigureRole mRole;
    int mIndex = 0;
    LogicIndex mId;

    void availablePositionsIncremental(ChessPositions& positions, int dx, int dy);
    void availableDiagonals(ChessPositions& positions);
    void availableStraights(ChessPositions& positions);
    ChessPositions mAvailablePositions;

    void availablePositionsChangeStatus();

public:
    ChessFigure(ChessBoard *b, FigureRole r, QChar imageLetter, bool isW, int i = 0 );
    void update();
    inline ChessSquare* square(){ return mSquare; }
    inline QChar abbrColor() { return mIsBlack ? 'B' : 'W'; }
    inline int index(){ return mIndex; }

    void settle(ChessSquare* onSquare);
    void exit();
    bool back();

    inline bool playing(){ return nullptr != mSquare;}
    inline bool isEnemy( ChessFigure* f){ return f->mIsBlack != mIsBlack; }

    // virtual int updateAvailablePositions(bool showOnTheBoard = true) = 0;
    int updateAvailablePositions(bool showOnTheBoard = true);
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

    inline FigureRole role(){ return mRole; }
    inline bool isKing(){ return mRole == FigureRole::King; }
    inline ChessBoard* board() { return mBoard; }
    virtual QString roleString() = 0;
    int value();

    inline LogicIndex id(){ return mId; }

};

#endif // CHESSFIGURE_H
