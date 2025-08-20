#include "figurepawn.h"
#include "chesssquare.h"

FigurePawn::FigurePawn(ChessBoard *b, bool isW, int index) : ChessFigure(b, ChessFigure::Pawn, isW, index )
{}

ChessPositions FigurePawn::availablePositions()
{
    if( !playing()) {
        return ChessPositions();
    }

    ChessPositions positions;
    ChessSquare *s = nullptr;

    if( isWhite() ) {
        s = square()->uleft();
        if( s->attackable(this) ) {
            positions.append(s);
        }

        s = square()->uright();
        if( s->attackable(this) ) {
            positions.append(s);
        }

        s = square()->up();
        if( s->isEmpty() ) {
            positions.append(s);
        }

    }else{
        s = square()->dleft();
        if( s->attackable(this) ) {
            positions.append(s);
        }

        s = square()->dright();
        if( s->attackable(this) ) {
            positions.append(s);
        }

        s = square()->down();
        if( s->isEmpty() ) {
            positions.append(s);
        }

        return positions;
    }
}
