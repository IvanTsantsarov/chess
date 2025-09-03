#ifndef FIGUREBISHOP_H
#define FIGUREBISHOP_H

#include <chessfigure.h>

class FigureBishop : public ChessFigure
{
public:
    FigureBishop(ChessBoard *b, bool isW, int index);

    QString roleString(){ return "Bishop"; }
};

#endif // FIGUREBISHOP_H
