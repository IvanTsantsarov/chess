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

Logic::Logic(LogicBoard* b, LogicFigures *f)
{
    gatherBoardPosibleMoves(b, f);
}
