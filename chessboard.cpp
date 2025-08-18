#include <QGraphicsRectItem>

#include "chessboard.h"
#include "chesssquare.h"
#include "chessfigure.h"

ChessBoard::ChessBoard(QObject *parent, QColor blackColor)
    : QGraphicsScene{parent}
{

    setBackgroundBrush(QBrush(QColor(168, 93, 50)));

    mBrushB = QBrush(blackColor);
    mPenB = QPen(blackColor);

    // Create Squares
    mSquares = QVector<QVector<ChessSquare*>>(8);
    for( auto y = 0; y < CHESS_SIDE_SQUARES; y ++) {
        mSquares[y] = QVector<ChessSquare*>(CHESS_SIDE_SQUARES);
        for( auto x = 0; x < CHESS_SIDE_SQUARES; x ++) {
            QGraphicsRectItem* item = new QGraphicsRectItem();
            addItem(item);

            ChessSquare* square = new ChessSquare(x, y, item);
            mSquares[y][x] = square;

            bool isWhite = square->isWhite();
            item->setBrush( isWhite ?  mBrushW : mBrushB );
            item->setPen( isWhite ?  mPenW : mPenB );
        }
    }

    for( auto y = 0; y < CHESS_SIDE_SQUARES; y ++) {
        for( auto x = 0; x < CHESS_SIDE_SQUARES; x ++) {
            ChessSquare* square = mSquares[y][x];
            mSquaresAbr[square->abr()] = square;
        }
    }

    // Create Figures
    for( auto ti = 0; ti < CHESS_FIGURES_TEAMS; ti ++ ) {
        bool isWhite = ti < 1;
        mFigures.append( QVector<ChessFigure*>(CHESS_FIGURES_TEAM_COUNT) );

        QVector<ChessFigure*>& row = mFigures[ti];

        // Create pawns
        for( auto fi = 0; fi < CHESS_SIDE_SQUARES; fi ++ ) {
            ChessFigure* figure = new ChessFigure(ChessFigure::Type::Pawn, isWhite, fi);
            row[fi] = figure;
            addItem(figure->item());
        }

        // Create others
        row[CHESS_SIDE_SQUARES + 0] = new ChessFigure(ChessFigure::Type::Rook, isWhite, 0);
        row[CHESS_SIDE_SQUARES + 1] = new ChessFigure(ChessFigure::Type::Rook, isWhite, 1);
        row[CHESS_SIDE_SQUARES + 2] = new ChessFigure(ChessFigure::Type::Knight, isWhite, 0);
        row[CHESS_SIDE_SQUARES + 3] = new ChessFigure(ChessFigure::Type::Knight, isWhite, 1);
        row[CHESS_SIDE_SQUARES + 4] = new ChessFigure(ChessFigure::Type::Bishop, isWhite, 0);
        row[CHESS_SIDE_SQUARES + 5] = new ChessFigure(ChessFigure::Type::Bishop, isWhite, 1);
        row[CHESS_SIDE_SQUARES + 6] = new ChessFigure(ChessFigure::Type::Queen, isWhite);
        row[CHESS_SIDE_SQUARES + 7] = new ChessFigure(ChessFigure::Type::King, isWhite);

        // Add them to the scene
        for( auto fi = 0; fi < CHESS_SIDE_SQUARES; fi ++ ) {
            ChessFigure* figure = row[CHESS_SIDE_SQUARES + fi];
            addItem(figure->item());
        }

    }

    // Save map with abbriviations
    for( auto ti = 0; ti < CHESS_FIGURES_TEAMS; ti ++ ) {
        for( auto fi = 0; fi < CHESS_FIGURES_TEAM_COUNT; fi ++ ) {
            ChessFigure* figure = mFigures[ti][fi];
            mFiguresAbr[figure->abr()] = figure;
        }
    }

    settleBoard();
}

void ChessBoard::resize(int sideSize)
{
    setSceneRect(QRect(0, 0, sideSize, sideSize));

    int squareSide = sideSize / CHESS_SIDE_SQUARES;
    for( auto y = 0; y < CHESS_SIDE_SQUARES; y ++) {
        for( auto x = 0; x < CHESS_SIDE_SQUARES; x ++) {
            ChessSquare* square = mSquares[y][x];
            square->resize(x * squareSide, y * squareSide, squareSide);
        }
    }

    for( auto ti = 0; ti < CHESS_FIGURES_TEAMS; ti ++ ) {
        for( auto fi = 0; fi < CHESS_FIGURES_TEAM_COUNT; fi ++ ) {
            ChessFigure* figure = mFigures[ti][fi];
            figure->resize();
        }
    }
}


void ChessBoard::settleFigure(const QString& figureAbr, const QString& squareAbr)
{
    ChessFigure* f = mFiguresAbr[figureAbr];
    ChessSquare* s = mSquaresAbr[squareAbr];
    f->settle(s);
}

void ChessBoard::settleBoard()
{
    settleFigure("WR0", "A1");
    settleFigure("WK0", "B1");
    settleFigure("WB0", "C1");
    settleFigure("WK",  "D1");
    settleFigure("WQ",  "E1");
    settleFigure("WB1", "F1");
    settleFigure("WK1", "G1");
    settleFigure("WR1", "H1");

    settleFigure("WP0", "A2");
    settleFigure("WP1", "B2");
    settleFigure("WP2", "C2");
    settleFigure("WP3", "D2");
    settleFigure("WP4", "E2");
    settleFigure("WP5", "F2");
    settleFigure("WP6", "G2");
    settleFigure("WP7", "H2");

    settleFigure("BP0", "A7");
    settleFigure("BP1", "B7");
    settleFigure("BP2", "C7");
    settleFigure("BP3", "D7");
    settleFigure("BP4", "E7");
    settleFigure("BP5", "F7");
    settleFigure("BP6", "G7");
    settleFigure("BP7", "H7");

    settleFigure("BR0", "A8");
    settleFigure("BK0", "B8");
    settleFigure("BB0", "C8");
    settleFigure("BK",  "D8");
    settleFigure("BQ",  "E8");
    settleFigure("BB1", "F8");
    settleFigure("BK1", "G8");
    settleFigure("BR1", "H8");
}
