#ifndef PLAYER_H
#define PLAYER_H

#include "chessfigure.h"
#include <QObject>

class ChessBoard;
class Logic;

class Player : public QObject
{
    Q_OBJECT

    Logic* mLogic = nullptr;
    ChessBoard* mBoard = nullptr;

    ChessFigure* selectRandomFigure(bool withWhites);

public:
    explicit Player(ChessBoard* b, QObject *parent = nullptr);
    ~Player();

    ChessFigure *moveRandom(bool isWhite , bool isAnimated = false);

    bool simulate();



signals:
};

#endif // PLAYER_H
