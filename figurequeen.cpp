#include "figurequeen.h"

FigureQueen::FigureQueen(ChessBoard *b, bool isW) : ChessFigure(b, ChessFigure::Queen, isW )
{

}

ChessPositions FigureQueen::availablePositions()
{
    ChessPositions positions;
    availableDiagonals(positions);
    availableStraights(positions);
    return positions;
}
