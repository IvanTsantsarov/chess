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


bool Player::strategy(bool isWhite, ChessFigure **figOut, ChessSquare **sqOut)
{
    ChessFigure* fig = nullptr;
    ChessSquare* sq = nullptr;

    QList<ChessFigure*> outcome; // threads
    QList<ChessFigure*> income; // hits

    if( isWhite) {

    }


    *figOut = fig;
    *sqOut = sq;
    return true;
}
