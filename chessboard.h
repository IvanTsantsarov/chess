#ifndef CHESSBOARD_H
#define CHESSBOARD_H

#include <QGraphicsScene>
#include <QMap>
#include <QTimer>

class ChessSquare;
class ChessFigure;
class DraggableRect;
class MainWindow;
class Logic;
class LogicBoard;
class LogicFigures;

typedef QVector<ChessSquare*> Squares;
typedef QVector<ChessFigure*> Figures;


class ChessBoard : public QGraphicsScene
{
    typedef struct MoveStruct {
        QString figure, square;
        MoveStruct() {};
        MoveStruct(ChessFigure* f, ChessSquare* toSquare);
    }Move;

    QVector<MoveStruct> mMoves;
    int mCurrentMove = 0;
    bool mIsAnimatingReplay = false;
    void addMove(ChessFigure *f, ChessSquare* toSquare);
    void clearMoves(){ mMoves.clear(); }

    QVector<QVector<ChessSquare*>> mSquares;
    QMap<QString, ChessSquare*> mSquaresAbbr;

    QVector<Figures> mFigures;
    QMap<QString, ChessFigure*> mFiguresAbbr;
    QMap<QString, ChessFigure*> mWhitePrisoners, mBlackPrisoners;

    QColor mColorW, mColorB, mColorGr, mColorSel;

    int mSquareSide = 0;
    ChessFigure* mActiveFigure = nullptr;

    QTimer mTimerBlink;
    bool mIsBlink = false;

    ChessSquare* mActiveFigureAvailableSquare = nullptr;

    void updateAvailableSquaresStatus();

    MainWindow* mw();

    bool mIsWaitPlayerToMove = false;
    bool mIsWaitComputerMove = false;
    MoveStruct mComputerMove;

    bool mIsWhiteEnabledPicking = true;
    bool mIsBlackEnabledPicking = true;

    Logic * mLogic = nullptr;
    LogicBoard* mLogicBoard = nullptr;

    void imprison(ChessFigure* fig);

public:

    ChessFigure* move(ChessFigure* f, ChessSquare* toSquare, bool isRecord = true);

    explicit ChessBoard(QObject *parent,
                        QColor blackColor = Qt::black,
                        QColor whiteColor = Qt::white,
                        QColor groundColor = Qt::lightGray,
                        QColor selectionColor = Qt::darkGray);
    void setFont(const QFont &fnt);
    void resize(int sideSize);
    void settleFigure(const QString& figureAbbr, const QString& squareAbbr);
    void settleBoard(bool isClearMoves = true, bool isClearPows = true);

    ChessSquare* pointToSquare(QPointF pt);
    ChessSquare* squareByIndex(int x, int y);
    ChessSquare* squareByAbbr(const QString& abbr);

    QColor whiteColor(){ return mColorW; }
    QColor blackColor(){ return mColorB; }
    QColor groundColor(){ return mColorGr; }
    QColor selColor(){ return mColorSel; }

    ChessFigure* figure(bool isBlack, int index){ return mFigures[static_cast<int>(isBlack)][index]; }
    inline ChessFigure* figure(const QString& abbr){ return mFiguresAbbr[abbr]; }
    ChessFigure* selectRandomFigure(bool withWhites);


    void replayReset();
    inline int replayCurrentMove(){ return mCurrentMove; }
    inline int replayAllMoves(){ return mMoves.count(); }
    bool replayMove();
    bool replayIsFinished(){ return mCurrentMove >= mMoves.count(); };
    bool replayIsStarting(){ return !mCurrentMove; };
    bool isAnimatingReplay(){ return mIsAnimatingReplay; }

    void enableFiguresPicking(bool isWhite, bool is = true);
    void waitToPlayerMove() { mIsWaitPlayerToMove = true; }
    bool isWaitingPlayerToMove() { return mIsWaitPlayerToMove;}
    bool isWaitingComputerToMove() { return !mIsWaitComputerMove;}

    ChessFigure* king(bool isWhite);

    void playAnimatedComputerMove(ChessFigure *fig, ChessSquare *sq);

    ~ChessBoard();

    inline Logic* logic(){ return mLogic; }
    inline LogicBoard* logicBoard(){ return mLogicBoard; }

    void updateAvailableMoves();
    int availableFiguresCount(bool isWhite);
    Figures availableFigures(bool isWhite);
    Figures& team(bool isWhite) {return mFigures[isWhite ? 0 : 1];}

public slots:
    void onFigurePick(DraggableRect* dr, QPointF pos);
    void onFigureMove(DraggableRect *dr, QPointF pos);
    void onFigureDrop(DraggableRect *dr, QPointF pos);
    void onBlink();
    void onReplayAnimEnd();
    void onComputerPlayAnimEnd();
};

#endif // CHESSBOARD_H
