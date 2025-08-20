#include "figureknight.h"
#include "chesssquare.h"

FigureKnight::FigureKnight(ChessBoard *b, bool isW, int index) : ChessFigure(b, ChessFigure::Knight, isW, index )
{

}

ChessPositions FigureKnight::availablePositions()
{
    ChessPositions positions;
    ChessSquare *s = nullptr;
    ChessSquare *sjmp = nullptr;

    // check up
    s = square()->up();
    if( s ) {
        s = s->up();
        if( s ) {

            sjmp = s->left();
            if( sjmp->available(this) ) {
                positions.append(sjmp);
            }

            sjmp = s->right();
            if( sjmp->available(this) ) {
                positions.append(sjmp);
            }
        }
    }

    // check down
    s = square()->down();
    if( s ) {
        s = s->down();
        if( s ) {

            sjmp = s->left();
            if( sjmp->available(this) ) {
                positions.append(sjmp);
            }

            sjmp = s->right();
            if( sjmp->available(this) ) {
                positions.append(sjmp);
            }
        }
    }


    // check left
    s = square()->left();
    if( s ) {
        s = s->left();
        if( s ) {
            sjmp = s->up();
            if( sjmp->available(this) ) {
                positions.append(sjmp);
            }

            sjmp = s->down();
            if( sjmp->available(this) ) {
                positions.append(sjmp);
            }
        }
    }

    // check left
    s = square()->right();
    if( s ) {
        s = s->right();
        if( s ) {

            sjmp = s->up();
            if( sjmp->available(this) ) {
                positions.append(sjmp);
            }

            sjmp = s->down();
            if( sjmp->available(this) ) {
                positions.append(sjmp);
            }

        }
    }

    return positions;
}
