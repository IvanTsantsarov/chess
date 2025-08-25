#ifndef FIGUREKNIGHT_H
#define FIGUREKNIGHT_H

#include "chessfigure.h"

class FigureKnight : public ChessFigure
{
public:
    FigureKnight(ChessBoard *b, bool isW, int index);
    // int updateAvailablePositions(bool showOnTheBoard = true);
};

#endif // FIGUREKNIGHT_H
