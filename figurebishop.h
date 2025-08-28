#ifndef FIGUREBISHOP_H
#define FIGUREBISHOP_H

#include <chessfigure.h>

class FigureBishop : public ChessFigure
{
public:
    FigureBishop(ChessBoard *b, bool isW, int index);
    // int updateAvailablePositions(bool showOnTheBoard = true);

    QString roleString(){ return "Bishop"; }
};

#endif // FIGUREBISHOP_H
