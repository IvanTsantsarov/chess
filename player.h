#ifndef PLAYER_H
#define PLAYER_H

#include "chessfigure.h"
#include <QObject>

class ChessBoard;
class Logic;


#define FIGURE_WORTH_KING 10
#define FIGURE_WORTH_QUEEN 9
#define FIGURE_WORTH_ROOK 5
#define FIGURE_WORTH_KNIGHT 3
#define FIGURE_WORTH_BISHOP 3
#define FIGURE_WORTH_PAWN 1

class Player : public QObject
{
    Q_OBJECT

    Logic* mLogic = nullptr;
    ChessBoard* mBoard = nullptr;

    enum MoveType{
        Random = 0,
        Strategic = 1,
        DeepMind = 2
    };


    typedef struct MoveStruct {
        int weight = 0;
        ChessFigure* figure = nullptr;
    }Move;

    ChessFigure *move(MoveType type, bool isWhite , bool isAnimated = false);

    bool strategy(bool isWhite, ChessFigure** figOut, ChessSquare** sqOut );

public:
    explicit Player(ChessBoard* b, QObject *parent = nullptr);
    ~Player();

    ChessFigure *moveRandom(bool isWhite , bool isAnimated = false) { return move(MoveType::Random, isWhite, isAnimated); }

    ChessFigure *moveStrategic(bool isWhite , bool isAnimated = false) { return move(MoveType::Strategic, isWhite, isAnimated); }

    ChessFigure *moveDeep(bool isWhite , bool isAnimated = false){ return move(MoveType::DeepMind, isWhite, isAnimated); }


    bool simulate();





signals:
};

#endif // PLAYER_H
