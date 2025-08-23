#include "logic.h"

Logic::Logic() {

}

LogicBoard::LogicBoard()
{
    clear();
}

LogicBoard::LogicBoard(LogicFigures &figures)
{
    clear();
    for( auto i = 0; i < CHESS_FIGURES_COUNT; i ++) {
        mSquares[figures[i]] = i | FLAG_FULL;
    }
}

void LogicBoard::clear()
{
    for( auto i = 0; i < CHESS_ALL_SQUARES; i ++) {
        mSquares[i] = 0;
    }
}



FigureRole roleByIndex(LogicIndex idx)
{
    switch(idx) {
    case WRL: case WRR: case BRL: case BRR: return FigureRole::Rook; break;
    case WKL: case WKR: case BKL: case BKR: return FigureRole::Knight; break;
    case WBL: case WBR: case BBL: case BBR: return FigureRole::Bishop; break;
    case WQ: case BQ: return FigureRole::Queen; break;
    case WK: case BK: return FigureRole::King; break;
    default: return FigureRole::Pawn; break;
    }

    return FigureRole::Pawn;
}

