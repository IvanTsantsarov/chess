#ifndef LOGIC_H
#define LOGIC_H

#include <cstdint>
#include <cstring>
#include "chessdefines.h"


/*
 * 1 bit : is white
 *
    0x000|000|0|0 - is figure
            |  \
          Role  White/Black
*/

#define P2I (__x__, __y__) (((__y__) << 3) + (__x__) )
#define I2Y (__x__, __y__) ((__y__ << 3) + __x__)

typedef uint8_t LogicSquare;

typedef enum LogicIndex {
    WRL = 0x0,
    WKL = 0x1,
    WBL = 0x2,
    WQ  = 0x3,
    WK  = 0x4,
    WBR = 0x5,
    WKR = 0x6,
    WRR = 0x7,

    WP1 = 0x8,
    WP2 = 0x9,
    WP3 = 0xA,
    WP4 = 0xB,
    WP5 = 0xC,
    WP6 = 0xD,
    WP7 = 0xE,
    WP8 = 0xF,

    BRL = 0x10,
    BKL = 0x11,
    BBL = 0x12,
    BQ  = 0x13,
    BK  = 0x14,
    BBR = 0x15,
    BKR = 0x16,
    BRR = 0x17,

    BP1 = 0x18,
    BP2 = 0x19,
    BP3 = 0x1A,
    BP4 = 0x1B,
    BP5 = 0x1C,
    BP6 = 0x1D,
    BP7 = 0x1E,
    BP8 = 0x1F
} LogicRole;

#define FLAG_BLACK  0x10
#define FLAG_FULL 0x80

#define IS_FULL(__sq__) ( (__sq__) & FLAG_FULL)
#define IS_EMPTY(__sq__) (!IS_FULL(__sq__))
#define IS_BLACK(__sq__) (__sq__ & FLAG_BLACK)
#define ARE_ENEMIES(__sql__, __sqr__) (IS_BLACK(__sql__) != IS_BLACK(__sqr__))
#define IS_WHITE(__sq__) (!IS_BLACK(__sq__))
#define SQ_ROLE(__sq__) ((__sq__) & 0x7)
#define POS_TO_INDEX(__x__, __y__) (( (__y__) << 3) | __x__)

#define POS_X(__pos__) (((__pos__) & 0xE) >> 1)
#define POS_Y(__pos__) (((__pos__) & 0x70) >> 4)

FigureRole roleByIndex(LogicIndex idx);

typedef uint16_t LogicMove;
#define MV_SQUARE(__mv__) (__mv__ >> 8)
#define MV_FIGURE(__mv__) (__mv__ & 0xFF)
#define MV_CREATE(__fig__,__sq__) ( (__fig__) | ((__sq__) << 8) )


struct LogicFigures {
    LogicSquare mArray[CHESS_FIGURES_COUNT];

    inline LogicSquare& operator[](LogicSquare idx){ return mArray[idx]; }
    inline LogicSquare& at(LogicSquare idx){ return mArray[idx]; }

    LogicFigures(LogicFigures* figures, LogicMove mv) {
        memcpy( mArray, figures->mArray, sizeof(mArray) );
        LogicSquare figureIdx = MV_FIGURE(mv);
        mArray[figureIdx] = MV_SQUARE(mv);
    }

    LogicFigures() {
        // nobbles
        for( auto x = 0; x < CHESS_SIDE_SQUARES;  x++) {
            settle(x, 0, static_cast<LogicIndex>(x + LogicIndex::WRL) );
            settle(x, 6, static_cast<LogicIndex>(x + LogicIndex::BRL) );
        }
        // pawns
        for( auto x = 0; x < CHESS_SIDE_SQUARES;  x++) {
            settle(x, 1, static_cast<LogicIndex>(x + LogicRole::WP1) );
            settle(x, 6, static_cast<LogicIndex>(x + LogicRole::BP1) );
        }
    }

    inline void settle(LogicSquare x, LogicSquare y, LogicIndex idx) {
        mArray[idx] = POS_TO_INDEX(x, y) | FLAG_FULL;
    }

    inline void exit(LogicRole role) {
        mArray[role] &= ~FLAG_FULL;
    }
};


struct LogicBoard {
    LogicSquare mSquares[CHESS_ALL_SQUARES];
    int mStartMoves = 0, mEndMoves = 0;
    LogicBoard();
    LogicBoard(LogicFigures* figures);
    void clear();
    inline LogicSquare& operator[](LogicSquare idx){ return mSquares[idx]; }
    inline LogicSquare at(LogicSquare x, LogicSquare y){ return mSquares[POS_TO_INDEX(x, y)]; }
};


class Logic
{
    LogicBoard mBoard;

    int mIndexAvailableMoves = 0;
    LogicMove* mAvailableMoves = nullptr;

    inline FigureRole role(LogicSquare s) { return static_cast<FigureRole>(SQ_ROLE(s)); }

    void gatherIncrement(LogicBoard* b, LogicIndex f, LogicSquare sq, int dx, int dy);
    void gatherDiagonals(LogicBoard* b, LogicIndex f, LogicSquare sq );
    void gatherStraits(LogicBoard* b, LogicIndex f, LogicSquare sq );

    void gatherPawn(LogicBoard* b, LogicIndex f, LogicSquare x, LogicSquare y );

public:

    Logic();
    int beginAvailableMove(){ return mIndexAvailableMoves; };

    inline void storeAvailableMove(LogicMove m){
        mAvailableMoves[mIndexAvailableMoves++] = m;
    };

    inline void storeAvailableMove(LogicIndex fig, LogicSquare sq){
        mAvailableMoves[mIndexAvailableMoves++] = MV_CREATE(fig, sq);
    }
    int endAvailableMove(){ return mIndexAvailableMoves; };

    void gatherPosibleMoves(LogicBoard* b, LogicFigures *f);
};

#endif // LOGIC_H
