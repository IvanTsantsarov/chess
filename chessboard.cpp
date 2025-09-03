#include <QGraphicsRectItem>
#include <QPropertyAnimation>
#include <QApplication>

#include "chessdefines.h"
#include "chessboard.h"
#include "chesssquare.h"


#include "logic.h"
#include "mainwindow.h"
#include "figurequeen.h"
#include "figureking.h"
#include "figurerook.h"
#include "figurebishop.h"
#include "figureknight.h"
#include "figurepawn.h"

#define STATUS_BLINK_INTERVAL 200


ChessBoard::MoveStruct::MoveStruct(ChessFigure *f, ChessSquare *toSquare)
{
    figure = f->abbr();
    square = toSquare->abbr();
}

void ChessBoard::addMove(ChessFigure *f, ChessSquare *toSquare)
{
    Move m( f, toSquare );
    mMoves.append(m);
}

MainWindow *ChessBoard::mw()
{
    return static_cast<MainWindow*>( parent() );
}

void ChessBoard::imprison(ChessFigure *fig)
{
    fig->exit();

    if( fig->isBlack() ) {
        mBlackPrisoners[fig->abbr()] = fig;
    }else {
        mWhitePrisoners[fig->abbr()] = fig;
    }

    mw()->imprison(fig);
}

ChessBoard::ChessBoard(QObject *parent, QColor blackColor, QColor whiteColor, QColor groundColor, QColor selectionColor)
    : QGraphicsScene{parent}
{
    mColorB = blackColor;
    mColorW = whiteColor;
    mColorGr = groundColor;
    mColorSel = selectionColor;

    setBackgroundBrush( QBrush(groundColor) );

    QBrush bb(blackColor);
    QPen bp(blackColor);
    QBrush wb(whiteColor);
    QPen wp(whiteColor);

    // Create Squares
    mSquares = QVector<QVector<ChessSquare*>>(8);
    for( auto y = 0; y < CHESS_SIDE_SQUARES; y ++) {
        mSquares[y] = QVector<ChessSquare*>(CHESS_SIDE_SQUARES);
        for( auto x = 0; x < CHESS_SIDE_SQUARES; x ++) {
            ChessSquare* square = new ChessSquare( this, x, y );
            mSquares[y][x] = square;
            mSquaresAbbr[square->abbr()] = square;
        }
    }

    // Create Figures
    for( auto ti = 0; ti < CHESS_TEAMS; ti ++ ) {
        bool isBlack = ti;
        QVector<ChessFigure*> teamFigures = QVector<ChessFigure*>(CHESS_FIGURES_TEAM_COUNT);

        // Create others
        teamFigures[0] = new FigureRook(this, isBlack, 0);
        teamFigures[1] = new FigureKnight(this, isBlack, 0);
        teamFigures[2] = new FigureBishop(this, isBlack, 0);
        teamFigures[3] = new FigureKing(this, isBlack);
        teamFigures[4] = new FigureQueen(this, isBlack);
        teamFigures[5] = new FigureBishop(this, isBlack, 1);
        teamFigures[6] = new FigureKnight(this, isBlack, 1);
        teamFigures[7] = new FigureRook(this, isBlack, 1);

        // Create pawns
        for( auto fi = 0; fi < CHESS_SIDE_SQUARES; fi ++ ) {
            teamFigures[CHESS_SIDE_SQUARES + fi] = new FigurePawn(this, isBlack, fi);
        }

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

    mLogic = new Logic();
    mLogicBoard = new LogicBoard(this);
}

ChessBoard::~ChessBoard()
{
    delete mLogic;
    delete mLogicBoard;
}


void ChessBoard::updateAvailableMoves()
{
    LogicFigures figArray;
    for( LogicIndex i = WRL; i <= BP8; i = static_cast<LogicIndex>(i + 1) ) {
        bool isBlack = i & FLAG_BLACK;
        ChessFigure* f = mFigures[static_cast<int>(isBlack)][i & ~FLAG_BLACK];
        if( !f->playing() ) {
            continue;
        }

        figArray.mFigures[i] = POS_TO_INDEX(f->square()->x(), f->square()->y()) | FLAG_PLAYING;
    }

    mLogic->gatherBoardPosibleMoves(mLogicBoard, &figArray);


    for( auto ti = 0; ti < CHESS_TEAMS; ti ++ ) {
        for( auto fi = 0; fi < CHESS_FIGURES_TEAM_COUNT; fi ++ ) {
            ChessFigure* fig = figure(ti, fi);
            if( !fig->playing() ) {
                continue;
            }
            fig->updateAvailablePositions();
        }

    }

}

int ChessBoard::availableFiguresCount(bool isBlack)
{
    return CHESS_FIGURES_TEAM_COUNT - (isBlack? mBlackPrisoners.count() : mWhitePrisoners.count());
}

Figures ChessBoard::availableFigures(bool isBlack)
{
    Figures result;
    result.reserve(availableFiguresCount(isBlack));
    for( auto i = 0; i < CHESS_FIGURES_TEAM_COUNT; i ++) {
        ChessFigure* f = figure(isBlack, i);
        if( f->playing() ) {
            result.append(f);
        }
    }
    return result;
}

void ChessBoard::setFont(const QFont &fnt)
{
    // Save map with abbriviations
    for( auto ti = 0; ti < CHESS_TEAMS; ti ++ ) {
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
            square->resize(x * mSquareSide, (CHESS_SIDE_SQUARES - 1 - y) * mSquareSide, mSquareSide);
        }
    }

    for( auto ti = 0; ti < CHESS_TEAMS; ti ++ ) {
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

void ChessBoard::settleBoard(bool isClearMoves, bool isClearPows)
{
    if( isClearMoves ) {
        mMoves.clear();
    }

    if( isClearPows ) {
        mWhitePrisoners.clear();
        mBlackPrisoners.clear();
    }

    // clear squares
    for( auto y = 0; y < CHESS_SIDE_SQUARES; y ++) {
        for( auto x = 0; x < CHESS_SIDE_SQUARES; x ++) {
            mSquares[y][x]->setFigure(nullptr);
        }
    }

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

    updateAvailableMoves();
}

ChessSquare *ChessBoard::pointToSquare(QPointF pt)
{
    QPointF offset = sceneRect().topLeft();
    int x = (pt.x() - offset.x()) / mSquareSide;
    int y = CHESS_SIDE_SQUARES - (pt.y() - offset.y()) / mSquareSide;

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

ChessFigure *ChessBoard::figure(int index){
    bool isBlack = false;

    if( index > CHESS_FIGURES_TEAM_COUNT ) {
        isBlack = true;
        index -= CHESS_FIGURES_TEAM_COUNT;
    }

    return mFigures[isBlack][index];
}

ChessFigure * ChessBoard::move(ChessFigure *f, ChessSquare *toSquare, bool isRecord )
{
    ChessFigure* targetFigure = nullptr;

    QString logStr = QString("Move %1, %2 -> %3").arg(f->abbr(), f->square()->abbr(), toSquare->abbr());
    if( isRecord ) {
        addMove(f, toSquare);
        qDebug() << logStr;
        mw()->addLog(logStr);
    }

    if( toSquare->attackable(f) ) {
        targetFigure = toSquare->figure();
        imprison(targetFigure);
        mw()->addLog(QString("%1 out!").arg(targetFigure->abbr()));
    }

    // clear old position
    if( f->square() ) {
        f->square()->setFigure(nullptr);
    }

    // settle to new position
    f->settle(toSquare);

    // Check for game over
    if( targetFigure && targetFigure->isKing() ) {
        mw()->onGameOver( targetFigure->isBlack(), mMoves.count() );
    }

    updateAvailableMoves();

    return targetFigure;
}

ChessFigure *ChessBoard::selectRandomFigure(bool withBlacks)
{
    Figures figures = availableFigures(withBlacks);
    int rndIndex = (figures.count() - 1) * rand() / RAND_MAX;
    return figures[rndIndex];
}

void ChessBoard::replayReset()
{
    mCurrentMove = 0;
    settleBoard(false, true);
}


void ChessBoard::playAnimatedComputerMove(ChessFigure* fig, ChessSquare* sq)
{
    mComputerMove = Move(fig, sq);
    QPropertyAnimation* anim = fig->animateToPosition(sq->pos());
    mIsWaitComputerMove = true;
    connect(anim, &QPropertyAnimation::finished, this, &ChessBoard::onComputerPlayAnimEnd );
}

void ChessBoard::onComputerPlayAnimEnd()
{
    ChessFigure* fig = mFiguresAbbr[mComputerMove.figure];
    ChessSquare* squareEnd = squareByAbbr(mComputerMove.square );
    move(fig, squareEnd, false);
    mIsWaitComputerMove = false;
}


bool ChessBoard::replayMove()
{
    if( mCurrentMove >= mMoves.count()) {
        return false;
    }

    const Move& m = mMoves[mCurrentMove];
    ChessFigure* fig = mFiguresAbbr[m.figure];
    ChessSquare* squareEnd = squareByAbbr(m.square );
    QPropertyAnimation* anim = fig->animateToPosition(squareEnd->pos());
    connect(anim, &QPropertyAnimation::finished, this, &ChessBoard::onReplayAnimEnd );
    mIsAnimatingReplay = true;
    return true;
}

void ChessBoard::onReplayAnimEnd()
{
    const Move& m = mMoves[mCurrentMove];
    ChessFigure* fig = mFiguresAbbr[m.figure];
    ChessSquare* squareEnd = squareByAbbr(m.square );
    move(fig, squareEnd, false);

    mCurrentMove ++;
    mIsAnimatingReplay = false;
}

void ChessBoard::onFigurePick(DraggableRect *dr, QPointF pos)
{
    mActiveFigure = static_cast<ChessFigure*>(dr);
    // qDebug() << "Figure pick:" << mActiveFigure->abbr() << pos;

    if( !mIsWhiteEnabledPicking && mActiveFigure->isWhite() ) {
        mActiveFigure = nullptr;
        return;
    }

    if( !mIsBlackEnabledPicking && mActiveFigure->isBlack() ) {
        mActiveFigure = nullptr;
        return;
    }

    mActiveFigure->availablePositionsChangeStatus();
    mActiveFigure->square()->setStatusFigure();
    mActiveFigure->zUp();
    mIsBlink = true;
}

void ChessBoard::onFigureMove(DraggableRect *dr, QPointF pos)
{
    ChessFigure* f = static_cast<ChessFigure*>(dr);

    if( mActiveFigure != f )  {
        qDebug() << "Warning:Figure moved is not the active one!" << f->abbr() << pos;
        return;
    }

    // ChessSquare* newAvailableSquare = mActiveFigure->closestAvailableSquare(pos);
    ChessSquare* newAvailableSquare = pointToSquare(pos);

    if( mActiveFigureAvailableSquare ) {
        if( mActiveFigureAvailableSquare != newAvailableSquare ) {
            mActiveFigureAvailableSquare->clearDropFlag();
        }
    }

    if( newAvailableSquare && mActiveFigure->isOnAvailablePositionsList(newAvailableSquare) ) {
        newAvailableSquare->setDropFlag();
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

    mActiveFigure->zUp(false);

    mActiveFigure->clearAvailabePositionsStatus();

    if( mActiveFigureAvailableSquare ) {
        mActiveFigureAvailableSquare->clearDropFlag();
    }

    ChessSquare* newSquare = pointToSquare(pos);

    if( !newSquare || !mActiveFigure->isOnAvailablePositionsList(newSquare) ) {
        mActiveFigure->animateToPosition(mActiveFigure->square()->pos());
    }else {
        move( mActiveFigure, newSquare );
        mIsWaitPlayerToMove = false;
    }

    mActiveFigure = nullptr;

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


void ChessBoard::enableFiguresPicking(bool isBlack, bool is )
{
    if( isBlack ) {
        mIsBlackEnabledPicking = is;
    }else {
        mIsWhiteEnabledPicking = is;
    }

    QVector<ChessFigure*>& figures = team(isBlack);
    foreach(ChessFigure* f, figures) {
        f->enablePicking(is);
    }
}

ChessFigure *ChessBoard::king(bool isBlack)
{
    return mFiguresAbbr[QString(isBlack? "BK" : "WK")];
}

