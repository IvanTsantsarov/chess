#include "figurebishop.h"

FigureBishop::FigureBishop(ChessBoard *b, bool isW, int index) : ChessFigure(b, Bishop, 'B', isW, index )
{
    mAbbr = QString( "%1%2%3" ) .arg(abbrColor()).arg('B').arg(mIndex ? 'R' : 'L');
}

