#ifndef FIGUREKNIGHT_H
#define FIGUREKNIGHT_H

#include "chessfigure.h"

class FigureKnight : public ChessFigure
{
public:
    FigureKnight(ChessBoard *b, bool isW, int index);
    // int updateAvailablePositions(bool showOnTheBoard = true);
    QString roleString(){ return "Knight"; }
};

#endif // FIGUREKNIGHT_H
