#include "figurequeen.h"

FigureQueen::FigureQueen(ChessBoard *b, bool isW) : ChessFigure(b, FigureRole::Queen, 'Q', isW )
{
    mAbbr = QString( "%1%2" ).arg(abbrColor()).arg('Q');
}

/*
int FigureQueen::updateAvailablePositions(bool showOnTheBoard)
{
    mAvailablePositions.clear();
    availableDiagonals(mAvailablePositions);
    availableStraights(mAvailablePositions);
    if( showOnTheBoard ) {
        availablePositionsChangeStatus();
    }

    return mAvailablePositions.count();
}
*/
