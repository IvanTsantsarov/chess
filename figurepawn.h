#ifndef FIGUREPAWN_H
#define FIGUREPAWN_H

#include "chessfigure.h"

class FigurePawn : public ChessFigure
{
public:
    FigurePawn(ChessBoard *b, bool isW, int index);
    // int updateAvailablePositions(bool showOnTheBoard = true);
    QString roleString(){ return "Pawn"; }
};

#endif // FIGUREPAWN_H
