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
       not used  4th bit up is black
              \  /
          0x7|65|43210
           /        \
      playing      Role

*** "Black" flag shows color of the figure (Black or White)

------------------------------------------------
--- Byte (LogicSquare) in LogicFigures array
--- it shows where on the board is figure
------------------------------------------------
        (6th bit not used)
               /
          0x7|6|543|210
           /      \   \
      playing      Y   X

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
    WK  = 0x3,
    WQ  = 0x4,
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
    BK  = 0x13,
    BQ  = 0x14,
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
} LogicFigure;

typedef enum PossibleMovesIndexEnum {
    WRL_INDEX = 0x0,
    WKL_INDEX = WRL_INDEX + POSSIBLE_MOVES_ROOK,
    WBL_INDEX = WKL_INDEX + POSSIBLE_MOVES_KNIGHT,
    WK_INDEX  = WBL_INDEX + POSSIBLE_MOVES_BISHOP,
    WQ_INDEX  = WK_INDEX  + POSSIBLE_MOVES_KING,
    WBR_INDEX = WQ_INDEX  + POSSIBLE_MOVES_QUEEN,
    WKR_INDEX = WBR_INDEX + POSSIBLE_MOVES_BISHOP,
    WRR_INDEX = WKR_INDEX + POSSIBLE_MOVES_KNIGHT,
    WP1_INDEX = WRR_INDEX + POSSIBLE_MOVES_ROOK,
    WP2_INDEX = WP1_INDEX + POSSIBLE_MOVES_PAWN,
    WP3_INDEX = WP2_INDEX + POSSIBLE_MOVES_PAWN,
    WP4_INDEX = WP3_INDEX + POSSIBLE_MOVES_PAWN,
    WP5_INDEX = WP4_INDEX + POSSIBLE_MOVES_PAWN,
    WP6_INDEX = WP5_INDEX + POSSIBLE_MOVES_PAWN,
    WP7_INDEX = WP6_INDEX + POSSIBLE_MOVES_PAWN,
    WP8_INDEX = WP7_INDEX + POSSIBLE_MOVES_PAWN,

    BRL_INDEX = WP8_INDEX + POSSIBLE_MOVES_PAWN,
    BKL_INDEX = BRL_INDEX + POSSIBLE_MOVES_ROOK,
    BBL_INDEX = BKL_INDEX + POSSIBLE_MOVES_KNIGHT,
    BK_INDEX  = BBL_INDEX + POSSIBLE_MOVES_BISHOP,
    BQ_INDEX  = BK_INDEX  + POSSIBLE_MOVES_KING,
    BBR_INDEX = BQ_INDEX  + POSSIBLE_MOVES_QUEEN,
    BKR_INDEX = BBR_INDEX + POSSIBLE_MOVES_BISHOP,
    BRR_INDEX = BKR_INDEX + POSSIBLE_MOVES_KNIGHT,
    BP1_INDEX = BRR_INDEX + POSSIBLE_MOVES_ROOK,
    BP2_INDEX = BP1_INDEX + POSSIBLE_MOVES_PAWN,
    BP3_INDEX = BP2_INDEX + POSSIBLE_MOVES_PAWN,
    BP4_INDEX = BP3_INDEX + POSSIBLE_MOVES_PAWN,
    BP5_INDEX = BP4_INDEX + POSSIBLE_MOVES_PAWN,
    BP6_INDEX = BP5_INDEX + POSSIBLE_MOVES_PAWN,
    BP7_INDEX = BP6_INDEX + POSSIBLE_MOVES_PAWN,
    BP8_INDEX = BP7_INDEX + POSSIBLE_MOVES_PAWN,

}PossibleMovesIndex;

const static uint16_t PossibleMovesIndicesArray[CHESS_FIGURES_COUNT]
    = {
        WRL_INDEX,
        WKL_INDEX,
        WBL_INDEX,
        WK_INDEX ,
        WQ_INDEX ,
        WBR_INDEX,
        WKR_INDEX,
        WRR_INDEX,
        WP1_INDEX,
        WP2_INDEX,
        WP3_INDEX,
        WP4_INDEX,
        WP5_INDEX,
        WP6_INDEX,
        WP7_INDEX,
        WP8_INDEX,
        BRL_INDEX,
        BKL_INDEX,
        BBL_INDEX,
        BK_INDEX ,
        BQ_INDEX ,
        BBR_INDEX,
        BKR_INDEX,
        BRR_INDEX,
        BP1_INDEX,
        BP2_INDEX,
        BP3_INDEX,
        BP4_INDEX,
        BP5_INDEX,
        BP6_INDEX,
        BP7_INDEX,
        BP8_INDEX
};

#define FLAG_BLACK  0x10
#define FLAG_PLAYING 0x80
#define FLAG_ENEMY 0x40

#define IS_PLAYING(__sq__) ( (__sq__) & FLAG_PLAYING)
#define IS_EMPTY(__sq__) (!IS_PLAYING(__sq__))
#define IS_BLACK(__sq__) ((__sq__) & FLAG_BLACK)
#define IS_ENEMY(__sq__) ((__sq__) & FLAG_ENEMY)
#define TEAM_INDEX(__idx__) ((__idx__) & 0x0F)
#define ARE_ENEMIES(__sql__, __sqr__) (IS_BLACK(__sql__) != IS_BLACK(__sqr__))
#define IS_WHITE(__sq__) (!IS_BLACK(__sq__))
#define SQ_ROLE(__sq__) ((__sq__) & 0xF)
#define POS_TO_INDEX(__x__, __y__) (( (__y__) << 3) | __x__)
#define INDEX_PURE(__idx__) ((__idx__) & 0x3F )

#define POS_X(__pos__) ((__pos__) & 0x7)
#define POS_Y(__pos__) (((__pos__) & 0x38) >> 3)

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

    LogicSquare mFigures[CHESS_FIGURES_COUNT] = {0};

    inline LogicSquare& operator[](LogicSquare idx){ return mFigures[idx]; }
    inline LogicSquare& at(LogicSquare idx){ return mFigures[idx]; }

    LogicFigures(){}

    LogicFigures(LogicFigures* figures, LogicMove mv) {
        memcpy( mFigures, figures->mFigures, sizeof(mFigures) );
        LogicSquare figureIdx = MV_FIGURE(mv);
        mFigures[figureIdx] = MV_SQUARE(mv);
    }

    void settle() {

        // nobbles
        for( auto x = 0; x < CHESS_SIDE_SQUARES;  x++) {
            settle(x, 0, static_cast<LogicIndex>(x + LogicFigure::WRL) );
            settle(x, 6, static_cast<LogicIndex>(x + LogicFigure::BRL) );
        }
        // pawns
        for( auto x = 0; x < CHESS_SIDE_SQUARES;  x++) {
            settle(x, 1, static_cast<LogicIndex>(x + LogicFigure::WP1) );
            settle(x, 6, static_cast<LogicIndex>(x + LogicFigure::BP1) );
        }
    }

    inline void settle(LogicSquare x, LogicSquare y, LogicIndex idx, bool isPlaying = true) {
        mFigures[idx] = POS_TO_INDEX(x, y) | (isPlaying ? FLAG_PLAYING : 0x0);
    }

    inline void exit(LogicFigure fig) {
        mFigures[fig] &= ~FLAG_PLAYING;
    }
};


class ChessBoard;
class ChessFigure;

struct LogicBoard {
    LogicSquare mSquares[CHESS_ALL_SQUARES];

    LogicSquare mAvailableMoves[POSSIBLE_MOVES_ALL] = {0};
    LogicSquare mAvailableMovesCount[CHESS_FIGURES_COUNT] = {0};

    LogicSquare mProtectingMoves[POSSIBLE_MOVES_ALL] = {0};
    LogicSquare mProtectingMovesCount[CHESS_FIGURES_COUNT] = {0};

    void clearAvailableMoves() {
        for( auto i = 0; i < POSSIBLE_MOVES_ALL; i ++ ) {
            mAvailableMoves[i] = 0;
        }

        for( auto i = 0; i < CHESS_FIGURES_COUNT; i ++ ) {
            mAvailableMovesCount[i] = 0;
        }
    }

    inline void storeAvailableMove(LogicIndex fig, LogicSquare sq){
        int count = mAvailableMovesCount[fig];
        mAvailableMoves[PossibleMovesIndicesArray[fig] + count] = sq;
        mAvailableMovesCount[fig]++;
    }

    inline int availableMovesCount(LogicIndex fig) {
        return mAvailableMovesCount[fig];
    }

    inline LogicSquare availableMove(LogicIndex fig, LogicIndex idx) {
        return mAvailableMoves[PossibleMovesIndicesArray[fig] + idx];
    }

    bool isAvailableMove(bool isBlack, const LogicIndex sqIndex);

    inline void storeProtectingMove(LogicIndex fig, LogicSquare sq){
        int count = mProtectingMovesCount[fig];
        mProtectingMoves[PossibleMovesIndicesArray[fig] + count] = sq;
        mProtectingMovesCount[fig]++;
    }

    inline int protectingMovesCount(LogicIndex fig) {
        return mProtectingMovesCount[fig];
    }

    inline LogicSquare protectingMove(LogicIndex fig, LogicIndex idx) {
        return mProtectingMoves[PossibleMovesIndicesArray[fig] + idx];
    }

    bool isProtectingMove(bool isBlack, const LogicIndex sqIndex);


    LogicBoard();
    LogicBoard(LogicFigures* figures);
    LogicBoard(ChessBoard* board);
    void init(LogicFigures *figures);
    void clear();
    inline LogicSquare& operator[](LogicSquare idx){ return mSquares[idx]; }
    inline LogicSquare square(LogicSquare x, LogicSquare y){ return mSquares[POS_TO_INDEX(x, y)]; }
    inline LogicSquare square(LogicSquare index){ return mSquares[index]; }
};


class Logic
{
    unsigned int mMovesAhead = 0;


    inline FigureRole role(LogicSquare s) { return static_cast<FigureRole>(SQ_ROLE(s)); }

    void gatherIncrement(LogicBoard* b, LogicIndex f, int x, int y, int dx, int dy);
    void gatherDiagonals(LogicBoard* b, LogicIndex f, LogicSquare x , LogicSquare y );
    void gatherStraits(LogicBoard* b, LogicIndex f, LogicSquare x , LogicSquare y);

    bool storeIfEmpty(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y);
    bool storeIfOccupied(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y);
    bool storeIfEmptyOrOccupied(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y);

public:

    Logic(unsigned int movesAheadCount = 1);
    Logic(LogicBoard* b, LogicFigures *f);
    ~Logic();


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
    LogicSquare sq = b->square(x, y);
    if( IS_EMPTY( sq ) ) {
        b->storeAvailableMove( f, POS_TO_INDEX(x, y));
        return true;
    }

    return false;
}

// Returns true if the square is occupied
inline bool Logic::storeIfOccupied(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y)
{
    LogicSquare sq = b->square(x, y);
    if( IS_EMPTY(sq) ) {
        return false;
    }
    if( ARE_ENEMIES( f, sq )  ) {
        b->storeAvailableMove( f, POS_TO_INDEX(x, y) );
    }else {
        b->storeProtectingMove( f, POS_TO_INDEX(x, y) );
    }

    return true;
}

// Returns false when shoul not continue in this direction,
// or when the square is not empty
inline bool Logic::storeIfEmptyOrOccupied(LogicBoard *b, LogicIndex f, LogicSquare x, LogicSquare y)
{
    if( storeIfOccupied(b, f, x, y)) {
        return false;
    }

    b->storeAvailableMove( f, POS_TO_INDEX(x, y) );
    return true;
}

#endif // LOGIC_H
