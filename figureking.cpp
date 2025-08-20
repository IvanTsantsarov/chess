#include "figureking.h"
#include "chesssquare.h"

FigureKing::FigureKing(ChessBoard *b, bool isW) : ChessFigure(b, ChessFigure::King, isW )
{

}

ChessPositions FigureKing::availablePositions()
{
    if( !playing()) {
        return ChessPositions();
    }

    ChessPositions positions;
    ChessSquare* s = square()->uleft();
    if( s && s->available(this) ) {
        positions.append(s);
    }

    s = square()->uright();
    if( s && s->available(this) ) {
        positions.append(s);
    }

    s = square()->dleft();
    if( s && s->available(this) ) {
        positions.append(s);
    }

    s = square()->dright();
    if( s && s->available(this) ) {
        positions.append(s);
    }

    s = square()->up();
    if( s && s->available(this) ) {
        positions.append(s);
    }

    s = square()->down();
    if( s && s->available(this) ) {
        positions.append(s);
    }

    s = square()->left();
    if( s && s->available(this) ) {
        positions.append(s);
    }

    s = square()->right();
    if( s && s->available(this) ) {
        positions.append(s);
    }

    return positions;
}
