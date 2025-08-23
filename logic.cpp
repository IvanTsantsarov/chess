#include "logic.h"

Logic::Logic() {

}


LogicBoard::LogicBoard()
{
    clear();
}

LogicBoard::LogicBoard(LogicFigures *figures)
{
    clear();
    for( auto i = 0; i < CHESS_FIGURES_COUNT; i ++) {
        mSquares[figures->at(i)] = i | FLAG_FULL;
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




void Logic::gatherIncrement(LogicBoard *b, LogicIndex f, LogicSquare sq, int dx, int dy)
{
    int startX = static_cast<int>(POS_X(sq));
    int startY = static_cast<int>(POS_Y(sq));
    while(1) {
        startX += dx;
        if( startX < 0 || startX >= CHESS_SIDE_SQUARES) {
            break;
        }
        startY += dy;
        if( startY < 0 || startY >= CHESS_SIDE_SQUARES) {
            break;
        }
        LogicSquare newSq = b->at(startX, startY);
        if( IS_FULL(newSq) ) {
            if( ARE_ENEMIES(f, newSq) ) {
                storeAvailableMove(f, newSq);
                break;
            }
        }else {
            storeAvailableMove(f, newSq);
        }
    }
    // b->mEndMoves = endAvailableMove();
}

void Logic::gatherDiagonals(LogicBoard *b, LogicIndex f, LogicSquare sq)
{
    gatherIncrement(b, f, sq, -1, -1);
    gatherIncrement(b, f, sq,  1, -1);
    gatherIncrement(b, f, sq,  1,  1);
    gatherIncrement(b, f, sq, -1,  1);
}

void Logic::gatherStraits(LogicBoard *b, LogicIndex f, LogicSquare sq)
{
    gatherIncrement(b, f, sq, -1, 0);
    gatherIncrement(b, f, sq,  1, 0);
    gatherIncrement(b, f, sq,  0, -1);
    gatherIncrement(b, f, sq,  0,  1);
}

void Logic::gatherPawn(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y )
{
    if( IS_WHITE(f) ) {

        if( !y ) {
            //TODO: Here you can interchange figure
            return;
        }

        if( IS_EMPTY( b->at(x, y - 1) ) ) {
            storeAvailableMove( f, POS_TO_INDEX(x, y - 1));
        }
    }else {

    }

    if( x ) {
        LogicSquare sq = b->at(x - 1, y - 1);
        if( IS_FULL(sq) && ARE_ENEMIES( f, sq ) ) {
            storeAvailableMove( f, POS_TO_INDEX(x - 1, y - 1));
        }
    }else
    if (x < (CHESS_SIDE_SQUARES-1) ){
        LogicSquare sq = b->at(x + 1, y - 1);
        if( IS_FULL(sq) && ARE_ENEMIES( f,sq) ) {
            storeAvailableMove( f, POS_TO_INDEX(x + 1, y - 1));
        }
    }
}




void Logic::gatherPosibleMoves(LogicBoard *b, LogicFigures* f)
{
    b->mStartMoves = beginAvailableMove();


    for( LogicIndex fi = WRL; fi < CHESS_FIGURES_COUNT; fi = static_cast<LogicIndex>(fi + 1)) {
        LogicSquare sq = f->at(fi);
        if( IS_EMPTY(sq) ) {
            continue;
        }

        FigureRole r = roleByIndex(fi);
        LogicSquare x = POS_X(sq);
        LogicSquare y = POS_Y(sq);

        switch(r) {
        case FigureRole::Pawn: gatherPawn(b, fi, x, y); break;
        }
    }
}
