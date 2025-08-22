#include "figurerook.h"

FigureRook::FigureRook(ChessBoard *b, bool isW, int index) : ChessFigure(b, ChessFigure::Rook, isW, index )
{
    mAbbr = QString( "%1%2%3" ) .arg(abbrColor()).arg('R').arg(mIndex ? 'R' : 'L');
}
void FigureRook::updateAvailablePositions()
{
    mAvailablePositions.clear();
    availableStraights(mAvailablePositions);
}
