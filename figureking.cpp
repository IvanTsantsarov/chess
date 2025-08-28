#include "figureking.h"
#include "chesssquare.h"

FigureKing::FigureKing(ChessBoard *b, bool isW) : ChessFigure(b, FigureRole::King, 'K', isW )
{
    mAbbr = QString( "%1%2" ).arg(abbrColor()).arg('K');
}

/*
int FigureKing::updateAvailablePositions(bool showOnTheBoard)
{
    mAvailablePositions.clear();

    ChessSquare* s = square()->uleft();
    if( s && s->available(this) ) {
        mAvailablePositions.append(s);
    }

    s = square()->uright();
    if( s && s->available(this) ) {
        mAvailablePositions.append(s);
    }

    s = square()->dleft();
    if( s && s->available(this) ) {
        mAvailablePositions.append(s);
    }

    s = square()->dright();
    if( s && s->available(this) ) {
        mAvailablePositions.append(s);
    }

    s = square()->up();
    if( s && s->available(this) ) {
        mAvailablePositions.append(s);
    }

    s = square()->down();
    if( s && s->available(this) ) {
        mAvailablePositions.append(s);
    }

    s = square()->left();
    if( s && s->available(this) ) {
        mAvailablePositions.append(s);
    }

    s = square()->right();
    if( s && s->available(this) ) {
        mAvailablePositions.append(s);
    }

    if( showOnTheBoard ) {
        availablePositionsChangeStatus();
    }

    return mAvailablePositions.count();
}
*/
