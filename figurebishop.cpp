#include "figurebishop.h"

FigureBishop::FigureBishop(ChessBoard *b, bool isW, int index) : ChessFigure(b, ChessFigure::Bishop, isW, index )
{
    mAbbr = QString( "%1%2%3" ) .arg(abbrColor()).arg('B').arg(mIndex ? 'R' : 'L');
}

int FigureBishop::updateAvailablePositions(bool showOnTheBoard)
{
    mAvailablePositions.clear();
    availableDiagonals(mAvailablePositions);

    if( showOnTheBoard ) {
        availablePositionsChangeStatus();
    }

    return mAvailablePositions.count();
}
