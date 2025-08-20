#ifndef FIGUREKING_H
#define FIGUREKING_H

#include "chessfigure.h"

class FigureKing : public ChessFigure
{
public:
    FigureKing(ChessBoard *b, bool isW);
    ChessPositions availablePositions();
};

#endif // FIGUREKING_H
