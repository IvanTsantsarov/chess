#include "figurerook.h"

FigureRook::FigureRook(ChessBoard *b, bool isW, int index) : ChessFigure(b, FigureRole::Rook, 'R', isW, index )
{
    mAbbr = QString( "%1%2%3" ) .arg(abbrColor()).arg('R').arg(mIndex ? 'R' : 'L');
}

