#ifndef FIGUREKING_H
#define FIGUREKING_H

#include "chessfigure.h"

class FigureKing : public ChessFigure
{
public:
    FigureKing(ChessBoard *b, bool isW);
    QString roleString(){ return "King"; }
};

#endif // FIGUREKING_H
