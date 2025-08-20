#ifndef CHESSFIGURE_H
#define CHESSFIGURE_H

#include <QString>
#include <QList>
#include "chesselement.h"

class ChessSquare;

#define FIGURE_TYPES_COUNT 6

typedef QList<ChessSquare*> ChessPositions;


class ChessFigure: public ChessElement
{

public:
    typedef enum FigureType{
        King = 0,
        Queen = 1,
        Rook = 2,
        Bishop = 3,
        Knight = 4,
        Pawn = 5
    } Type;

private:
    Type mType;
    int mIndex = 0;
    ChessSquare* mSquare = nullptr;

protected:
    void availablePositionsIncremental(ChessPositions& positions, int dx, int dy);
    void availableDiagonals(ChessPositions& positions);
    void availableStraights(ChessPositions& positions);

public:
    ChessFigure(ChessBoard *b, Type t, bool isW, int i = 0 );
    void update();
    inline ChessSquare* square(){ return mSquare; }


    void settle(ChessSquare* s);
    void setFont(const QFont &fnt);
    inline bool playing(){ return nullptr != mSquare;}
    inline bool isEnemy( ChessFigure* f){ return f->isWhite() != isWhite(); }

    virtual ChessPositions availablePositions() = 0;
};

#endif // CHESSFIGURE_H
