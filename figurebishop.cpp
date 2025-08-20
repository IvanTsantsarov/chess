#include "figurebishop.h"

FigureBishop::FigureBishop(ChessBoard *b, bool isW, int index) : ChessFigure(b, ChessFigure::Bishop, isW, index )
{}

ChessPositions FigureBishop::availablePositions()
{
    ChessPositions positions;
    availableDiagonals(positions);
    return positions;
}
