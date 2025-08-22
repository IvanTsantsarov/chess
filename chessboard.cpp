#include <QGraphicsRectItem>

#include "chessdefines.h"
#include "chessboard.h"
#include "chesssquare.h"

#include "figurequeen.h"
#include "figureking.h"
#include "figurerook.h"
#include "figurebishop.h"
#include "figureknight.h"
#include "figurepawn.h"

#define STATUS_BLINK_INTERVAL 200

void ChessBoard::clearAvailableSquare()
{
    if( mActiveFigureAvailableSquare ) {
        mActiveFigureAvailableSquare->clearStatus();
        mActiveFigureAvailableSquare = nullptr;
    }
}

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

            ChessSquare* square = new ChessSquare( this, x, y );
            mSquares[y][x] = square;

            bool isWhite = square->isWhite();
            square->item()->setBrush( isWhite ?  mBrushW : mBrushB );
            square->item()->setPen( isWhite ?  mPenW : mPenB );
        }
    }

    for( auto y = 0; y < CHESS_SIDE_SQUARES; y ++) {
        for( auto x = 0; x < CHESS_SIDE_SQUARES; x ++) {
            ChessSquare* square = mSquares[y][x];
            QString abbr = square->abbr();
            mSquaresAbbr[abbr] = square;
        }
    }

    // Create Figures
    for( auto ti = 0; ti < CHESS_FIGURES_TEAMS; ti ++ ) {
        bool isWhite = ti < 1;
        QVector<ChessFigure*> teamFigures = QVector<ChessFigure*>(CHESS_FIGURES_TEAM_COUNT);

        // Create pawns
        for( auto fi = 0; fi < CHESS_SIDE_SQUARES; fi ++ ) {
            teamFigures[fi] = new FigurePawn(this, isWhite, fi);
        }

        // Create others
        teamFigures[CHESS_SIDE_SQUARES + 0] = new FigureRook(this, isWhite, 0);
        teamFigures[CHESS_SIDE_SQUARES + 1] = new FigureRook(this, isWhite, 1);
        teamFigures[CHESS_SIDE_SQUARES + 2] = new FigureKnight(this, isWhite, 0);
        teamFigures[CHESS_SIDE_SQUARES + 3] = new FigureKnight(this, isWhite, 1);
        teamFigures[CHESS_SIDE_SQUARES + 4] = new FigureBishop(this, isWhite, 0);
        teamFigures[CHESS_SIDE_SQUARES + 5] = new FigureBishop(this, isWhite, 1);
        teamFigures[CHESS_SIDE_SQUARES + 6] = new FigureQueen(this, isWhite);
        teamFigures[CHESS_SIDE_SQUARES + 7] = new FigureKing(this, isWhite);


        for( auto fi = 0; fi < CHESS_FIGURES_TEAM_COUNT; fi ++ ) {
            ChessFigure* figure = teamFigures[fi];
            mFiguresAbbr[figure->abbr()] = figure; // add to the abbriviation map
            // connect user interactions
            QObject::connect(figure, &DraggableRect::dragStarted,
                             this, &ChessBoard::onFigurePick);
            QObject::connect(figure, &DraggableRect::dragMoving,
                             this, &ChessBoard::onFigureMove);
            QObject::connect(figure, &DraggableRect::dragEnded,
                             this, &ChessBoard::onFigureDrop);
        }

        mFigures.append(teamFigures);
    }

    connect( &mTimerBlink, &QTimer::timeout, this, &ChessBoard::onBlink );
    mTimerBlink.start(STATUS_BLINK_INTERVAL);
}

void ChessBoard::setFont(const QFont &fnt)
{
    // Save map with abbriviations
    for( auto ti = 0; ti < CHESS_FIGURES_TEAMS; ti ++ ) {
        for( auto fi = 0; fi < CHESS_FIGURES_TEAM_COUNT; fi ++ ) {
            ChessFigure* figure = mFigures[ti][fi];
            figure->changeFont(fnt);
        }
    }

    for( auto y = 0; y < CHESS_SIDE_SQUARES; y ++) {
        for( auto x = 0; x < CHESS_SIDE_SQUARES; x ++) {
            ChessSquare* square = mSquares[y][x];
            square->changeFont(fnt);
        }
    }

}

void ChessBoard::resize(int sideSize)
{
    setSceneRect(QRect(0, 0, sideSize, sideSize));

    mSquareSide = sideSize / CHESS_SIDE_SQUARES;
    for( auto y = 0; y < CHESS_SIDE_SQUARES; y ++) {
        for( auto x = 0; x < CHESS_SIDE_SQUARES; x ++) {
            ChessSquare* square = mSquares[y][x];
            square->resize(x * mSquareSide, y * mSquareSide, mSquareSide);
        }
    }

    for( auto ti = 0; ti < CHESS_FIGURES_TEAMS; ti ++ ) {
        for( auto fi = 0; fi < CHESS_FIGURES_TEAM_COUNT; fi ++ ) {
            ChessFigure* figure = mFigures[ti][fi];
            figure->update();
        }
    }
}


void ChessBoard::settleFigure(const QString& figureAbbr, const QString& squareAbbr)
{
    ChessFigure* f = mFiguresAbbr[figureAbbr];
    ChessSquare* s = mSquaresAbbr[squareAbbr];
    f->settle(s);
}

void ChessBoard::settleBoard()
{
    settleFigure("WRL", "A1");
    settleFigure("WKL", "B1");
    settleFigure("WBL", "C1");
    settleFigure("WK",  "D1");
    settleFigure("WQ",  "E1");
    settleFigure("WBR", "F1");
    settleFigure("WKR", "G1");
    settleFigure("WRR", "H1");

    settleFigure("WP1", "A2");
    settleFigure("WP2", "B2");
    settleFigure("WP3", "C2");
    settleFigure("WP4", "D2");
    settleFigure("WP5", "E2");
    settleFigure("WP6", "F2");
    settleFigure("WP7", "G2");
    settleFigure("WP8", "H2");

    settleFigure("BP1", "A7");
    settleFigure("BP2", "B7");
    settleFigure("BP3", "C7");
    settleFigure("BP4", "D7");
    settleFigure("BP5", "E7");
    settleFigure("BP6", "F7");
    settleFigure("BP7", "G7");
    settleFigure("BP8", "H7");

    settleFigure("BRL", "A8");
    settleFigure("BKL", "B8");
    settleFigure("BBL", "C8");
    settleFigure("BK",  "D8");
    settleFigure("BQ",  "E8");
    settleFigure("BBR", "F8");
    settleFigure("BKR", "G8");
    settleFigure("BRR", "H8");
}

ChessSquare *ChessBoard::pointToSquare(QPointF pt)
{
    ChessSquare *s = nullptr;
    QPointF offset = sceneRect().topLeft();
    int x = (pt.x() - offset.x()) / mSquareSide;
    int y = (pt.y() - offset.y()) / mSquareSide;

    if( 0 > x || x >= CHESS_SIDE_SQUARES) {
        return nullptr;
    }

    if(0 > y || y >= CHESS_SIDE_SQUARES) {
        return nullptr;
    }

    return mSquares[y][x];
}

ChessSquare *ChessBoard::squareByIndex(int x, int y)
{
    if( x < 0 || x >= CHESS_SIDE_SQUARES ) {
        return nullptr;
    }

    if( y < 0 || y >= CHESS_SIDE_SQUARES ) {
        return nullptr;
    }

    return mSquares[y][x];
}

ChessSquare *ChessBoard::squareByAbbr(const QString &abbr)
{
    if( !mSquaresAbbr.contains(abbr)) {
        return nullptr;
    }

    return mSquaresAbbr[abbr];
}

void ChessBoard::move(ChessFigure *f, ChessSquare *toSquare)
{
    qDebug() << "Move " << f->abbr() << f->square()->abbr() << "->" << toSquare->abbr();

    if( toSquare->attackable(f) ) {
        ChessFigure* target = toSquare->figure();
        target->exit();
        if( target->isWhite() ) {
            mWhitePrisoners[target->abbr()] = target;
        }else {
            mBlackPrisoners[target->abbr()] = target;
        }
    }

    // clear old position
    if( f->square() ) {
        f->square()->setFigure(nullptr);
    }

    // settle to new position
    f->settle(toSquare);
}

void ChessBoard::onFigurePick(DraggableRect *dr, QPointF pos)
{
    mActiveFigure = static_cast<ChessFigure*>(dr);
    // qDebug() << "Figure pick:" << mActiveFigure->abbr() << pos;
    mActiveFigure->updateAvailablePositions();
    mActiveFigure->square()->setStatusFigure();
    mIsBlink = true;
}

void ChessBoard::onFigureMove(DraggableRect *dr, QPointF pos)
{
    ChessFigure* f = static_cast<ChessFigure*>(dr);

    if( mActiveFigure != f )  {
        qDebug() << "Warning:Figure moved is not the active one!" << f->abbr() << pos;
        return;
    }

    ChessSquare* currentSquare = pointToSquare(dr->center());
    if( !currentSquare ) {
        clearAvailableSquare();
        return;
    }

    ChessSquare* newAvailableSquare = mActiveFigure->closestAvailableSquare(pos);

    if( mActiveFigureAvailableSquare ) {
        if( mActiveFigureAvailableSquare != newAvailableSquare ) {
            mActiveFigureAvailableSquare->clearStatus();
        }
    }

    if( newAvailableSquare ) {
        newAvailableSquare->desideStatus(mActiveFigure);
        mActiveFigureAvailableSquare = newAvailableSquare;
    }
}

void ChessBoard::onFigureDrop(DraggableRect *dr, QPointF pos)
{
    ChessFigure* f = static_cast<ChessFigure*>(dr);
    if( mActiveFigure != f )  {
        qDebug() << "Warning:Figure dropped is not the active one!" << f->abbr() << pos;
        return;
    }

    mActiveFigure->square()->clearStatus();

    ChessSquare* newSquare = pointToSquare(pos);

    if( !newSquare || !mActiveFigure->isOnAvailablePositionsList(newSquare) ) {
        mActiveFigure->animateToPosition(mActiveFigure->square()->pos());
    }else {
        move( mActiveFigure, newSquare );
    }

    mActiveFigure = nullptr;
    clearAvailableSquare();

    // qDebug() << "Figure drop:" << f->abbr() << pos;
}

void ChessBoard::onBlink()
{
    for( auto y = 0; y < CHESS_SIDE_SQUARES; y ++) {
        for( auto x = 0; x < CHESS_SIDE_SQUARES; x ++) {
            mSquares[y][x]->blink(mIsBlink);
        }
    }

    mIsBlink = !mIsBlink;
}
