#include "logic.h"
#include "chessboard.h"
#include "chessfigure.h"
#include "chesssquare.h"


LogicBoard::LogicBoard(ChessBoard *board)
{
    int index = 0;
    LogicFigures figures;

    for( auto ti = 0; ti < CHESS_TEAMS; ti ++ ) {
        for( auto fi = 0; fi < CHESS_FIGURES_TEAM_COUNT; fi ++ ) {
            ChessFigure* figure = board->figure(ti, fi);
            ChessSquare* square = figure->square();
            if( square ) {
                figures.settle( square->x(), square->y_chess(), static_cast<LogicIndex>(index++), true );
            }else {
                figures.settle( 0, 0, static_cast<LogicIndex>(index++), false );
            }
        }
    }

    init(&figures);
}

Logic::Logic(ChessFigure *figure)
{
    mPossibleMovesAll = POSSIBLE_MOVES_QUEEN;
    mPossibleMoves = new LogicMove[mPossibleMovesAll];

    LogicBoard board(figure->board());

    LogicIndex idx = WRL;
    int idxf = figure->index();

    switch(figure->role()) {
    case FigureRole::King: idx = WK; break;
    case FigureRole::Queen: idx = WQ; break;
    case FigureRole::Bishop: idx = !idxf ? WBL : WBR; break;
    case FigureRole::Knight: idx = !idxf ? WKL : WKR; break;
    case FigureRole::Rook: idx = !idxf ? WRL : WRR; break;
    case FigureRole::Pawn: idx = static_cast<LogicIndex>(WP1 + idxf); break;
    }

    idx = static_cast<LogicIndex> ( static_cast<int>(idx) + (figure->isBlack() ? FLAG_BLACK : 0x0) );

    gatherByRole(figure->role(), &board, idx, figure->square()->x(), figure->square()->y_chess());

    figure->availablePositionsFromSquares(mPossibleMoves, mPossibleMovesIndex);
}
