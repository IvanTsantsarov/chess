#ifndef FIGUREQUEEN_H
#define FIGUREQUEEN_H

#include "chessfigure.h"

class FigureQueen : public ChessFigure
{
public:
    FigureQueen(ChessBoard *b, bool isW);
    void updateAvailablePositions();

};

#endif // FIGUREQUEEN_H
