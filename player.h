#ifndef PLAYER_H
#define PLAYER_H

#include "chessfigure.h"
#include <QObject>
#include <QRandomGenerator>

class ChessBoard;
class Logic;


#define FIGURE_WORTH_KING 10
#define FIGURE_WORTH_QUEEN 9
#define FIGURE_WORTH_ROOK 5
#define FIGURE_WORTH_KNIGHT 3
#define FIGURE_WORTH_BISHOP 3
#define FIGURE_WORTH_PAWN 1

class Hits {
public:
    struct Hit {
        ChessFigure* figure = nullptr;
        ChessFigure* target = nullptr;
        inline int value() const { return target ? target->value() : 0;}
        Hit(){}
        Hit(ChessFigure* f, ChessFigure* t): figure(f), target(t){};
        inline bool isValid(){ return figure && target; }
    };


private:
    QVector<Hit> mHits;
    QVector<Hit> mChecks;
    Hit mBest;


public:
    void append( const Hit& hit){
        if( hit.target->isKing() ) {
            mChecks.append(hit);
        }

        if( hit.value() > mBest.value()) {
            mBest = hit;
        }

        mHits.append(hit);
    }

    inline bool hasBestHit() { return mBest.figure != nullptr; }
    inline Hit bestHit() { return mBest; }
    inline bool anyHits(){ return mHits.count() > 0; }
    inline bool checksCount(){return mChecks.count();}
    inline bool isCheck(){return mChecks.count() > 0;}
    inline Hit check(int index = 0) { return mChecks[index];    }

    Hit hitOn(ChessFigure* fig)
    {
        foreach(const Hit& hit, mHits) {
            if(hit.target == fig) {
                return hit;
            }
        }

        return Hit();
    }



    // Begin and End for range-based for loop
    QList<Hit>::iterator begin() { return mHits.begin(); }
    QList<Hit>::iterator end()   { return mHits.end(); }
    QList<Hit>::const_iterator begin() const { return mHits.begin(); }
    QList<Hit>::const_iterator end()   const { return mHits.end(); }

};

class Player : public QObject
{
    Q_OBJECT

    QRandomGenerator mRnd;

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

    ChessFigure *move(MoveType type, bool isBlack , bool isAnimated = false);


    Hits gatherPossibleHits(bool isBlack );
    bool isCheckmate(bool isBlack);


    typedef struct ThreatsMapStruct {
        // contains square and figure that can move on that square
        QMap<ChessSquare *, ChessFigure*> map;

        QList<ChessSquare*> freeSquares()
        {
            QList<ChessSquare*> keys = map.keys();
            QList<ChessSquare*> result;
            result.reserve(keys.count());

            foreach( ChessSquare* key, keys ) {
                if( !map[key] ) {
                    result.append(key);
                }
            }

            return result;
        }
    }ThreatsMap;


    ThreatsMap gatherSafeSquares(ChessFigure* fig);

    enum StrategyAnswer {
        AllGood = 0,
        CheckMate = 1,
        NoMove = 2
    };

    bool escape(ChessFigure* fig);
    StrategyAnswer strategy(bool isBlack, ChessFigure** figOut, ChessSquare** sqOut );

public:
    explicit Player(ChessBoard* b, QObject *parent = nullptr);
    ~Player();

    ChessFigure *moveRandom(bool isBlack , bool isAnimated = false) { return move(MoveType::Random, isBlack, isAnimated); }

    ChessFigure *moveStrategic(bool isBlack, bool isAnimated = false) { return move(MoveType::Strategic, isBlack, isAnimated); }

    ChessFigure *moveDeep(bool isBlack, bool isAnimated = false){ return move(MoveType::DeepMind, isBlack, isAnimated); }


    bool simulate();

    void printPossibleHits(bool isBlack);

signals:
};

#endif // PLAYER_H
