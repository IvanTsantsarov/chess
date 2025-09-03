#include "figurepawn.h"
#include "chesssquare.h"

FigurePawn::FigurePawn(ChessBoard *b, bool isW, int index) : ChessFigure(b, FigureRole::Pawn, 'P', isW, index )
{
    mAbbr = QString( "%1%2%3" ) .arg(abbrColor()).arg('P').arg(mIndex + 1);
}

