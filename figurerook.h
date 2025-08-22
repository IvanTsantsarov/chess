#ifndef FIGUREROOK_H
#define FIGUREROOK_H

#include <chessfigure.h>

class FigureRook : public ChessFigure
{
public:
    FigureRook(ChessBoard *b, bool isW, int index);
    void updateAvailablePositions();

};

#endif // FIGUREROOK_H
