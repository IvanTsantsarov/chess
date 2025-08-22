#include "figurequeen.h"

FigureQueen::FigureQueen(ChessBoard *b, bool isW) : ChessFigure(b, ChessFigure::Queen, isW )
{
    mAbbr = QString( "%1%2" ).arg(abbrColor()).arg('Q');
}

void FigureQueen::updateAvailablePositions()
{
    mAvailablePositions.clear();
    availableDiagonals(mAvailablePositions);
    availableStraights(mAvailablePositions);
}
