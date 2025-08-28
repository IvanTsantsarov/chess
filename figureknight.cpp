#include "figureknight.h"
#include "chesssquare.h"

FigureKnight::FigureKnight(ChessBoard *b, bool isW, int index) : ChessFigure(b, FigureRole::Knight, 'H', isW, index )
{
    mAbbr = QString( "%1%2%3" ) .arg(abbrColor()).arg('K').arg(mIndex ? 'R' : 'L');
}

/*
int FigureKnight::updateAvailablePositions(bool showOnTheBoard)
{
    mAvailablePositions.clear();
    ChessSquare *s = nullptr;
    ChessSquare *sjmp = nullptr;

    // check up
    s = square()->up();
    if( s ) {
        s = s->up();
        if( s ) {

            sjmp = s->left();
            if( sjmp && sjmp->available(this) ) {
                mAvailablePositions.append(sjmp);
            }

            sjmp = s->right();
            if( sjmp && sjmp->available(this) ) {
                mAvailablePositions.append(sjmp);
            }
        }
    }

    // check down
    s = square()->down();
    if( s ) {
        s = s->down();
        if( s ) {

            sjmp = s->left();
            if( sjmp && sjmp->available(this) ) {
                mAvailablePositions.append(sjmp);
            }

            sjmp = s->right();
            if( sjmp && sjmp->available(this) ) {
                mAvailablePositions.append(sjmp);
            }
        }
    }


    // check left
    s = square()->left();
    if( s ) {
        s = s->left();
        if( s ) {
            sjmp = s->up();
            if( sjmp && sjmp->available(this) ) {
                mAvailablePositions.append(sjmp);
            }

            sjmp = s->down();
            if( sjmp && sjmp->available(this) ) {
                mAvailablePositions.append(sjmp);
            }
        }
    }

    // check left
    s = square()->right();
    if( s ) {
        s = s->right();
        if( s ) {

            sjmp = s->up();
            if( sjmp && sjmp->available(this) ) {
                mAvailablePositions.append(sjmp);
            }

            sjmp = s->down();
            if( sjmp && sjmp->available(this) ) {
                mAvailablePositions.append(sjmp);
            }
        }
    }

    if( showOnTheBoard ) {
        availablePositionsChangeStatus();
    }

    return mAvailablePositions.count();
}
*/
