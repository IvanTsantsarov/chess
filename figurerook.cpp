#include "figurerook.h"

FigureRook::FigureRook(ChessBoard *b, bool isW, int index) : ChessFigure(b, ChessFigure::Rook, isW, index )
{}

ChessPositions FigureRook::availablePositions()
{
    ChessPositions positions;
    availableStraights(positions);
    return positions;
}
