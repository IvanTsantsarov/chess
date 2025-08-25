#ifndef LOGIC_H
#define LOGIC_H

#include <cstdint>
#include <cstring>
#include "chessdefines.h"


/*

----------------------------------------------
--- Byte (LogicSquare) in LogicBoard array
--- it shows what is the figure on the board
----------------------------------------------
             (6 & 5 bits are not used)
               /
          0x7|65|4|3210
           /     /   \
      In game|Black|Role

*** "Black" flag shows color of the figure (Black or White)

------------------------------------------------
--- Byte (LogicSquare) in LogicFigures array
--- it shows where on the board is figure
------------------------------------------------
        (6th bit not used)
               /
          0x7|6|543|210
           /     /   \
     In game    Y     X

* X & Y is position on the board [0..7]. Both are index in the board array [0..63]
* "In game" flag is "1" when it is not been taken by the enemy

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
#define FLAG_PLAYING 0x80

#define IS_PLAYING(__sq__) ( (__sq__) & FLAG_PLAYING)
#define IS_EMPTY(__sq__) (!IS_PLAYING(__sq__))
#define IS_BLACK(__sq__) (__sq__ & FLAG_BLACK)
#define ARE_ENEMIES(__sql__, __sqr__) (IS_BLACK(__sql__) != IS_BLACK(__sqr__))
#define IS_WHITE(__sq__) (!IS_BLACK(__sq__))
#define SQ_ROLE(__sq__) ((__sq__) & 0x7)
#define POS_TO_INDEX(__x__, __y__) (( (__y__) << 3) | __x__)

#define POS_X(__pos__) ((__pos__) & 0x7)
#define POS_Y(__pos__) (((__pos__) & 0x1C) >> 3)

// extract only position, whitout FLAG_PLAYING
// but because index to figures array (with lenth CHESS_FIGURES_COUNT)
// you can use it directly to LogicBoard.mSquares index
// without decomposing to x and y
#define SQ_IDX(__pos__) ((__pos__) & 0x3F)


FigureRole roleByIndex(LogicIndex idx);

typedef uint16_t LogicMove;
#define MV_SQUARE(__mv__) ((__mv__) >> 8)
#define MV_FIGURE(__mv__) ((__mv__) & 0xFF)
#define MV_CREATE(__fig__,__sq__) ( (__fig__) | ((__sq__) << 8) )


struct LogicFigures {
    LogicSquare mFigures[CHESS_FIGURES_COUNT];

    inline LogicSquare& operator[](LogicSquare idx){ return mFigures[idx]; }
    inline LogicSquare& at(LogicSquare idx){ return mFigures[idx]; }

    LogicFigures(LogicFigures* figures, LogicMove mv) {
        memcpy( mFigures, figures->mFigures, sizeof(mFigures) );
        LogicSquare figureIdx = MV_FIGURE(mv);
        mFigures[figureIdx] = MV_SQUARE(mv);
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

    inline void settle(LogicSquare x, LogicSquare y, LogicIndex idx, bool isPlaying = true) {
        mFigures[idx] = POS_TO_INDEX(x, y) | (isPlaying ? FLAG_PLAYING : 0x0);
    }

    inline void exit(LogicRole role) {
        mFigures[role] &= ~FLAG_PLAYING;
    }
};


class ChessBoard;
class ChessFigure;

struct LogicBoard {
    LogicSquare mSquares[CHESS_ALL_SQUARES];
    int mStartMoves = 0, mEndMoves = 0;
    LogicBoard();
    LogicBoard(LogicFigures* figures);
    LogicBoard(ChessBoard* board);
    void init(LogicFigures *figures);
    void clear();
    inline LogicSquare& operator[](LogicSquare idx){ return mSquares[idx]; }
    inline LogicSquare at(LogicSquare x, LogicSquare y){ return mSquares[POS_TO_INDEX(x, y)]; }
    inline LogicSquare at(LogicSquare index){ return mSquares[index]; }
};


class Logic
{
    unsigned int mMovesAhead = 0;

    unsigned int mPossibleMovesIndex = 0;
    unsigned int mPossibleMovesAll = 0;
    LogicMove* mPossibleMoves = nullptr;

    inline FigureRole role(LogicSquare s) { return static_cast<FigureRole>(SQ_ROLE(s)); }

    void gatherIncrement(LogicBoard* b, LogicIndex f, int x, int y, int dx, int dy);
    void gatherDiagonals(LogicBoard* b, LogicIndex f, LogicSquare x , LogicSquare y );
    void gatherStraits(LogicBoard* b, LogicIndex f, LogicSquare x , LogicSquare y);

    bool storeIfEmpty(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y);
    void storeIfEnemy(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y);
    bool storeIfEmptyOrEnemy(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y);

public:

    Logic(unsigned int movesAheadCount = 1);
    Logic(ChessFigure* figure);
    ~Logic();

    int beginAvailableMove(){ return mPossibleMovesIndex; };

    inline void storeAvailableMove(LogicMove m){
        mPossibleMoves[mPossibleMovesIndex++] = m;
    };

    inline void storeAvailableMove(LogicIndex fig, LogicSquare sq){
        mPossibleMoves[mPossibleMovesIndex++] = MV_CREATE(fig, sq);
    }
    int endAvailableMove(){ return mPossibleMovesIndex; };

    void resetAvailableMove(){ mPossibleMovesIndex = 0; };

    void gatherKing(LogicBoard* b, LogicIndex f, LogicSquare x, LogicSquare y );
    void gatherQueen(LogicBoard* b, LogicIndex f, LogicSquare x, LogicSquare y );
    void gatherRook(LogicBoard* b, LogicIndex f, LogicSquare x, LogicSquare y );
    void gatherKnight(LogicBoard* b, LogicIndex f, LogicSquare x, LogicSquare y );
    void gatherBishop(LogicBoard* b, LogicIndex f, LogicSquare x, LogicSquare y );
    void gatherPawn(LogicBoard* b, LogicIndex f, LogicSquare x, LogicSquare y );

    void gatherByRole( FigureRole r, LogicBoard* b, LogicIndex f, LogicSquare x, LogicSquare y );

    void gatherBoardPosibleMoves(LogicBoard* b, LogicFigures *f);
};

// returns true if square is empty
inline bool Logic::storeIfEmpty(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y) {
    LogicSquare sq = b->at(x, y);
    if( IS_EMPTY( sq ) ) {
        storeAvailableMove( f, POS_TO_INDEX(x, y));
        return true;
    }

    return false;
}

inline void Logic::storeIfEnemy(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y)
{
    LogicSquare sq = b->at(x, y);
    if( IS_PLAYING(sq) && ARE_ENEMIES( f, sq ) ) {
        storeAvailableMove( f, POS_TO_INDEX(x, y) );
    }
}

// Returns false when shoul not continue in this direction,
// or when the square is not empty
inline bool Logic::storeIfEmptyOrEnemy(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y)
{
    LogicSquare sq = b->at(x, y);
    if( IS_PLAYING(sq) ) {
        if( ARE_ENEMIES( f, sq ) ) {
            storeAvailableMove( f, POS_TO_INDEX(x, y) );
        }
        return false;
    }

    storeAvailableMove( f, POS_TO_INDEX(x, y) );
    return true;
}

#endif // LOGIC_H
