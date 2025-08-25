#include <QApplication>

#include "player.h"
#include "chessboard.h"
#include "chessfigure.h"
#include "logic.h"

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

ChessFigure *Player::moveRandom(bool isWhite, bool isAnimated)
{
    bool moveCompleted = false;
    ChessFigure* targetHit = nullptr;
    while( !moveCompleted ) {

        ChessFigure* selFigure = mBoard->selectRandomFigure(isWhite);
        if( !selFigure->updateAvailablePositions(false) ) {
            continue;
        }

        ChessSquare* rndSquare = selFigure->randomAvailablePosition();

        if( isAnimated ) {
            mBoard->playAnimatedComputerMove(selFigure, rndSquare);
        }else {
            targetHit = mBoard->move(selFigure, rndSquare);
            selFigure->update();
        }

        qApp->processEvents();

        moveCompleted = true;
    }

    return targetHit;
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
