#ifndef FIGUREQUEEN_H
#define FIGUREQUEEN_H

#include "chessfigure.h"

class FigureQueen : public ChessFigure
{
public:
    FigureQueen(ChessBoard *b, bool isW);
    ChessPositions availablePositions();

};

#endif // FIGUREQUEEN_H
