#include "figurerook.h"

FigureRook::FigureRook(ChessBoard *b, bool isW, int index) : ChessFigure(b, FigureRole::Rook, 'R', isW, index )
{
    mAbbr = QString( "%1%2%3" ) .arg(abbrColor()).arg('R').arg(mIndex ? 'R' : 'L');
}

/*
int FigureRook::updateAvailablePositions(bool showOnTheBoard)
{
    mAvailablePositions.clear();
    availableStraights(mAvailablePositions);

    if( showOnTheBoard ) {
        availablePositionsChangeStatus();
    }

    return mAvailablePositions.count();
}
*/
