#ifndef FIGUREROOK_H
#define FIGUREROOK_H

#include <chessfigure.h>

class FigureRook : public ChessFigure
{
public:
    FigureRook(ChessBoard *b, bool isW, int index);
    // int updateAvailablePositions(bool showOnTheBoard = true);
    QString roleString(){ return "Rook"; }

};

#endif // FIGUREROOK_H
