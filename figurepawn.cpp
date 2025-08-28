#include "figurepawn.h"
#include "chesssquare.h"

FigurePawn::FigurePawn(ChessBoard *b, bool isW, int index) : ChessFigure(b, FigureRole::Pawn, 'P', isW, index )
{
    mAbbr = QString( "%1%2%3" ) .arg(abbrColor()).arg('P').arg(mIndex + 1);
}

/*
int FigurePawn::updateAvailablePositions(bool showOnTheBoard)
{
    mAvailablePositions.clear();
    ChessSquare *s = nullptr;

    if( isWhite() ) {
        s = square()->uleft();
        if( s && s->attackable(this) ) {
            mAvailablePositions.append(s);
        }

        s = square()->uright();
        if( s && s->attackable(this) ) {
            mAvailablePositions.append(s);
        }

        s = square()->up();
        if( s && s->isEmpty() ) {
            mAvailablePositions.append(s);

            if( square()->y() == 6) {
                s = s->up();
                if( s->isEmpty() ) {
                    mAvailablePositions.append(s);
                }
            }
        }

    }else{
        s = square()->dleft();
        if( s && s->attackable(this) ) {
            mAvailablePositions.append(s);
        }

        s = square()->dright();
        if( s && s->attackable(this) ) {
            mAvailablePositions.append(s);
        }

        s = square()->down();
        if( s && s->isEmpty() ) {
            mAvailablePositions.append(s);

            if( square()->y() == 1) {
                s = s->down();
                if( s->isEmpty() ) {
                    mAvailablePositions.append(s);
                }
            }
        }
    }

    if( showOnTheBoard ){
        availablePositionsChangeStatus();
    }

    return mAvailablePositions.count();
}
*/
