#include <QApplication>

#include "player.h"
#include "chessboard.h"
#include "chessfigure.h"
#include "logic.h"

ChessFigure *Player::move(MoveType type, bool isWhite, bool isAnimated)
{
    bool moveCompleted = false;
    ChessFigure* targetHit = nullptr;
    while( !moveCompleted ) {

        ChessFigure* selFigure = nullptr;
        ChessSquare* selSquare = nullptr;

        switch(type) {
        case Random:
            do {
                selFigure = mBoard->selectRandomFigure(isWhite);
            }while(!selFigure->updateAvailablePositions(false) );

            selSquare = selFigure->randomAvailablePosition();
            break;

        case Strategic:
        case DeepMind:
        {
            StrategyAnswer answer = strategy(isWhite, &selFigure, &selSquare);
            if( answer == NoMove ) {
                qDebug() << "No move available for " << (isWhite ? "Whites":"Blacks");
                return nullptr;
            }

        }
        break;
        }

        if( isAnimated ) {
            mBoard->playAnimatedComputerMove(selFigure, selSquare);
        }else {
            targetHit = mBoard->move(selFigure, selSquare);
            selFigure->update();
        }

        qApp->processEvents();

        moveCompleted = true;
    }

    return targetHit;
}

Hits Player::gatherPossibleHits(bool isWhite)
{
    Hits hits;
    
    LogicBoard* lb = mBoard->logicBoard();
    for( auto i = 0; i < CHESS_FIGURES_TEAM_COUNT; i ++) {
        LogicIndex fi = static_cast<LogicIndex>(isWhite? i : i + CHESS_FIGURES_TEAM_COUNT);
        ChessFigure* currentFigure = mBoard->figure(!isWhite, i);
        int count = lb->availableMovesCount(fi );
        for( int mi = 0; mi < count; mi ++) {
            LogicSquare sqPos = lb->availableMove(fi, static_cast<LogicIndex>(mi));
            LogicSquare sqContent = lb->square(sqPos);

            if( IS_EMPTY(sqContent) ) {
                continue;
            }

            bool isBlack = IS_BLACK(sqContent);
            int idx = TEAM_INDEX(sqContent);

            Hits::Hit hit;
            hit.figure = currentFigure;
            hit.target = mBoard->figure(isBlack, idx);
            hits.append(hit);
        }
    }

    return hits;
}



bool Player::isCheckmate(bool isWhite)
{

    return false;
}

Player::ThreatsMap Player::gatherSafeSquares(ChessFigure* fig )
{
    ThreatsMap map;

    LogicBoard* lb = mBoard->logicBoard();
    LogicIndex idx = static_cast<LogicIndex>(fig->id());

    // gather all available moves of threated figure
    int count = lb->availableMovesCount(idx);
    for( int mi = 0; mi < count; mi ++) {
        LogicSquare sqPos = lb->availableMove(idx, static_cast<LogicIndex>(mi));
        ChessSquare* sq = mBoard->squareByIndex(POS_X(sqPos), POS_Y(sqPos));
        map.map.insert(sq, nullptr);
    }

    // examine available moves for possible hits and mark the square as not not available (false)
    for( auto i = 0; i < CHESS_FIGURES_TEAM_COUNT; i ++) {
        LogicIndex fi = static_cast<LogicIndex>(!fig->isWhite()? i : i + CHESS_FIGURES_TEAM_COUNT);
        ChessFigure* currentFigure = mBoard->figure(!fig->isWhite(), i);
        int count = lb->availableMovesCount(fi);
        for( int mi = 0; mi < count; mi ++) {
            LogicSquare sqPos = lb->availableMove(fi, static_cast<LogicIndex>(mi));
            ChessSquare* sq = mBoard->squareByIndex(POS_X(sqPos), POS_Y(sqPos));
            if( map.map.contains(sq)){
                map.map[sq] = currentFigure;
            }
        }
    }

    return map;
}

Player::Player(ChessBoard *b, QObject *parent)
    : QObject{parent}
{
    mLogic = new Logic();
    mBoard = b;
}

Player::~Player()
{
    delete mLogic;
}

bool Player::simulate()
{
    if( !mBoard->figure("WK")->playing() || !mBoard->figure("BK")->playing() ) {
        return false;
    }

    bool isWhite = true;
    ChessFigure* fig = moveRandom(isWhite);
    while( !fig || (fig && !fig->isKing()) ) {
        isWhite = !isWhite;
        fig = moveRandom(isWhite);
    }

    return true;
}

void Player::printPossibleHits(bool isWhite)
{
    Hits threads = gatherPossibleHits(isWhite);
    if( threads.anyHits() ) {
        for( Hits::Hit& hit : threads) {
            qDebug() << hit.figure->abbr() << "->" << hit.target->abbr();
        }
    }else {
        qDebug() << "No available hits";
    }

}


Player::StrategyAnswer Player::strategy(bool isWhite, ChessFigure **figOut, ChessSquare **sqOut)
{
    ChessFigure* fig = nullptr;
    ChessSquare* sq = nullptr;

    Hits threads = gatherPossibleHits(!isWhite);
    Hits hits = gatherPossibleHits(isWhite);

    auto setupResult = [&figOut, &sqOut](const Hits::Hit& hit) {
        *figOut = hit.figure;
        *sqOut = hit.target->square();
    };

    // if check is raised
    if( threads.isCheck() ) {
        ChessFigure* king = mBoard->king(isWhite);
        ThreatsMap map = gatherSafeSquares(king);
        QList<ChessSquare*> freeSquares = map.freeSquares();

        // try to hit checker
        if( threads.checksCount() == 1 ) {
            Hits::Hit hitOnThreat = hits.hitOn(threads.check().figure);
            if( hitOnThreat.isValid() ) {
                setupResult(hitOnThreat);
                return AllGood;
            }
        }

        // TODO: decide between 3 variants:
        // 1-killing the threat, 2-escaping or blocking the path
        if( !freeSquares.count() ) {
            return CheckMate;
        }
        *figOut = king;
        *sqOut = freeSquares[mRnd.bounded(0, freeSquares.count()-1)];
        return AllGood;
    }


    if( hits.hasBestHit() ) {
        setupResult(hits.bestHit());
        return AllGood;
    }

    Figures figures = mBoard->team(isWhite);

    while( !sq) {

        if( !figures.count() ) {
            return NoMove;
        }

        int figIdx = figures.count() == 1 ? 0 : mRnd.bounded(0, figures.count()-1);
        fig = figures[figIdx];
        figures.removeAt(figIdx);

        ThreatsMap map = gatherSafeSquares(fig);
        QList<ChessSquare*> freeSquares = map.freeSquares();
        if( !freeSquares.count() ) {
            continue;
        }

        if( freeSquares.count() == 1 ) {
            sq = freeSquares[0];
        }else{
            sq = freeSquares[mRnd.bounded(0, freeSquares.count()-1)];
        }
    }


    //

    *figOut = fig;
    *sqOut = sq;
    return AllGood;
}
