#ifndef FIGUREPAWN_H
#define FIGUREPAWN_H

#include "chessfigure.h"

class FigurePawn : public ChessFigure
{
public:
    FigurePawn(ChessBoard *b, bool isW, int index);
    ChessPositions availablePositions();
};

#endif // FIGUREPAWN_H
