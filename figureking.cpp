#include "figureking.h"
#include "chesssquare.h"

FigureKing::FigureKing(ChessBoard *b, bool isW) : ChessFigure(b, FigureRole::King, 'K', isW )
{
    mAbbr = QString( "%1%2" ).arg(abbrColor()).arg('K');
}

