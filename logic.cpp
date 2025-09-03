#include "logic.h"
#include <QDebug>


Logic::Logic(unsigned int movesAheadCount)
{
    mMovesAhead = movesAheadCount;
}

Logic::~Logic()
{

}


bool LogicBoard::isAvailableMove(bool isBlack, const LogicIndex sqIndex)
{
    int startFigure = isBlack ? CHESS_FIGURES_TEAM_COUNT : 0;
    int endFigure = isBlack ? 2*CHESS_FIGURES_TEAM_COUNT-1 : CHESS_FIGURES_TEAM_COUNT-1;

    for( auto fi = startFigure; fi < endFigure; fi ++) {
        auto count = availableMovesCount(static_cast<LogicIndex>(fi));
        for( auto mi = 0; mi < count; mi ++) {
            if( mAvailableMoves[mi] == sqIndex ) {
                return true;
            }
        }
    }

    return false;
}

LogicBoard::LogicBoard()
{
    clear();
}

LogicBoard::LogicBoard(LogicFigures *figures)
{
    init(figures);
}

void LogicBoard::init(LogicFigures *figures)
{
    clear();
    clearAvailableMoves();

    for( auto i = 0; i < CHESS_FIGURES_COUNT; i ++) {
        LogicSquare idx = SQ_IDX(figures->at(i));
        mSquares[idx] = static_cast<LogicFigure>(i | FLAG_PLAYING) ;
    }
}


void LogicBoard::clear()
{
    for( auto i = 0; i < CHESS_ALL_SQUARES; i ++) {
        mSquares[i] = LogicIndex::NONE;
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


void Logic::gatherIncrement(LogicBoard *b, LogicIndex f, int x, int y, int dx, int dy)
{
    while(1) {

        x += dx;
        y += dy;

        if( x < 0 || x >= CHESS_SIDE_SQUARES ||
            y < 0 || y >= CHESS_SIDE_SQUARES ) {
            break;
        }

        if( !storeIfEmptyOrOccupied(b, f, x, y) ) {
            break;
        }
    }
}

void Logic::gatherDiagonals(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y )
{
    int startX = static_cast<int>(x);
    int startY = static_cast<int>(y);

    gatherIncrement(b, f, startX, startY, -1, -1);
    gatherIncrement(b, f, startX, startY,  1, -1);
    gatherIncrement(b, f, startX, startY,  1,  1);
    gatherIncrement(b, f, startX, startY, -1,  1);
}

void Logic::gatherStraits(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y)
{
    int startX = static_cast<int>(x);
    int startY = static_cast<int>(y);

    gatherIncrement(b, f, startX, startY, -1,  0);
    gatherIncrement(b, f, startX, startY,  1,  0);
    gatherIncrement(b, f, startX, startY,  0, -1);
    gatherIncrement(b, f, startX, startY,  0,  1);
}


void Logic::gatherKing(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y)
{
    // left side of the king
    if( x > 0 ) {
        storeIfEmptyOrOccupied(b, f, x - 1, y);

        if( y > 0 ) {
            storeIfEmptyOrOccupied(b, f, x - 1, y - 1);
        }

        if( y < (CHESS_SIDE_SQUARES-1)) {
            storeIfEmptyOrOccupied(b, f, x - 1, y + 1);
        }
    }

    // right side of the king
    if( x < (CHESS_SIDE_SQUARES-1)) {
        storeIfEmptyOrOccupied(b, f, x + 1, y);

        if( y > 0 ) {
            storeIfEmptyOrOccupied(b, f, x + 1, y - 1);
        }

        if( y < (CHESS_SIDE_SQUARES-1)) {
            storeIfEmptyOrOccupied(b, f, x + 1, y + 1);
        }
    }

    // down side
    if( y > 0 ) {
        storeIfEmptyOrOccupied(b, f, x , y - 1);
    }

    // up side
    if( y < (CHESS_SIDE_SQUARES-1)) {
        storeIfEmptyOrOccupied(b, f, x , y + 1);
    }
}

void Logic::gatherQueen(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y)
{
    gatherDiagonals(b, f, x, y);
    gatherStraits(b, f, x, y);
}

void Logic::gatherRook(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y)
{
    gatherStraits(b, f, x, y);
}

void Logic::gatherKnight(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y)
{
    // left side of the knight
    if( x > 1 ) {
        if( y > 0 ) {
            storeIfEmptyOrOccupied(b, f, x - 2, y - 1);
        }

        if( y < (CHESS_SIDE_SQUARES-1)) {
            storeIfEmptyOrOccupied(b, f, x - 2, y + 1);
        }
    }

    // right side of the knight
    if( x < (CHESS_SIDE_SQUARES-2)) {

        if( y > 0 ) {
            storeIfEmptyOrOccupied(b, f, x + 2, y - 1);
        }

        if( y < (CHESS_SIDE_SQUARES-1)) {
            storeIfEmptyOrOccupied(b, f, x + 2, y + 1);
        }
    }

    // down side of the knight
    if( y > 1 ) {
        if( x > 0 ) {
            storeIfEmptyOrOccupied(b, f, x - 1, y - 2);
        }

        if( x < (CHESS_SIDE_SQUARES-1)) {
            storeIfEmptyOrOccupied(b, f, x + 1, y - 2);
        }
    }

    // up side of the knight
    if( y < (CHESS_SIDE_SQUARES-2)) {
        if( x > 0 ) {
            storeIfEmptyOrOccupied(b, f, x - 1, y + 2);
        }

        if( x < (CHESS_SIDE_SQUARES-1)) {
            storeIfEmptyOrOccupied(b, f, x + 1, y + 2);
        }
    }
}

void Logic::gatherBishop(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y)
{
    gatherDiagonals(b, f, x, y);
}


void Logic::gatherPawn(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y )
{
    bool isWhite = IS_WHITE(f);

    // Interchange of the pawn and other figure should be hanled before this
    if( isWhite ) {
        if( 7 <= y ) {
            return;
        }
    }else {
        if( 0 >= y ) {
            return;
        }
    }

    y += isWhite ? 1 : -1;

    if( storeIfEmpty(b, f, x, y) ) {
        // store the jump in the begining
        if( isWhite ) {
            if( 2 == y ) {
                storeIfEmpty(b, f, x, y + 1);
            }
        }else {
            if( 5 == y ) {
                storeIfEmpty(b, f, x, y - 1);
            }
        }
    }

    if( x ) {
        storeIfOccupied(b, f, x - 1, y );
    }

    if (x < (CHESS_SIDE_SQUARES-1) ){
        storeIfOccupied(b, f, x + 1, y);
    }
}

void Logic::gatherByRole(FigureRole r, LogicBoard* b, LogicIndex f, LogicSquare x, LogicSquare y )
{
    switch(r) {
        case FigureRole::King: gatherKing(b, f, x, y); break;
        case FigureRole::Queen: gatherQueen(b, f, x, y); break;
        case FigureRole::Rook: gatherRook(b, f, x, y); break;
        case FigureRole::Bishop: gatherBishop(b, f, x, y); break;
        case FigureRole::Knight: gatherKnight(b, f, x, y); break;
        case FigureRole::Pawn: gatherPawn(b, f, x, y); break;
    }
}


void Logic::gatherBoardPosibleMoves(LogicBoard *b, LogicFigures* f)
{
    b->init(f);

    for( LogicIndex fi = WRL; fi <= BP8; fi = static_cast<LogicIndex>(fi + 1)) {
        LogicSquare pos = f->at(fi);
        if( IS_EMPTY(pos) ) {
            continue;
        }

        FigureRole r = roleByIndex(fi);
        LogicSquare x = POS_X(pos);
        LogicSquare y = POS_Y(pos);

        gatherByRole(r, b, fi, x, y);
    }
}
