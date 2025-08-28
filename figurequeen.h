#ifndef FIGUREQUEEN_H
#define FIGUREQUEEN_H

#include "chessfigure.h"

class FigureQueen : public ChessFigure
{
public:
    FigureQueen(ChessBoard *b, bool isW);
    // int updateAvailablePositions(bool showOnTheBoard = true);
    QString roleString(){ return "Queen"; }

};

#endif // FIGUREQUEEN_H
