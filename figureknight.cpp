#include "figureknight.h"
#include "chesssquare.h"

FigureKnight::FigureKnight(ChessBoard *b, bool isW, int index) : ChessFigure(b, FigureRole::Knight, 'H', isW, index )
{
    mAbbr = QString( "%1%2%3" ) .arg(abbrColor()).arg('K').arg(mIndex ? 'R' : 'L');
}

