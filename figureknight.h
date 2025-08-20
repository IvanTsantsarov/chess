#ifndef FIGUREKNIGHT_H
#define FIGUREKNIGHT_H

#include "chessfigure.h"

class FigureKnight : public ChessFigure
{
public:
    FigureKnight(ChessBoard *b, bool isW, int index);
    ChessPositions availablePositions();
};

#endif // FIGUREKNIGHT_H
