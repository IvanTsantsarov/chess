#ifndef CHESSBOARD_H
#define CHESSBOARD_H

#include <QGraphicsScene>
#include <QMap>
#include <QTimer>

class ChessSquare;
class ChessFigure;
class DraggableRect;

class ChessBoard : public QGraphicsScene
{
    QVector<QVector<ChessSquare*>> mSquares;
    QMap<QString, ChessSquare*> mSquaresAbbr;

    QVector<QVector<ChessFigure*>> mFigures;
    QMap<QString, ChessFigure*> mFiguresAbbr;
    QMap<QString, ChessFigure*> mWhitePrisoners, mBlackPrisoners;

    QBrush mBrushW = QBrush(Qt::white);
    QBrush mBrushB = QBrush(Qt::black);
    QPen mPenW = QPen(Qt::white);
    QPen mPenB = QPen(Qt::black);

    int mSquareSide = 0;
    ChessFigure* mActiveFigure = nullptr;
    ChessSquare* mActiveFigureAvailableSquare = nullptr;

    void clearAvailableSquare();

    QTimer mTimerBlink;
    bool mIsBlink = false;

public:
    explicit ChessBoard(QObject *parent, QColor blackColor = Qt::black);
    void setFont(const QFont &fnt);
    void resize(int sideSize);
    void settleFigure(const QString& figureAbbr, const QString& squareAbbr);
    void settleBoard();

    ChessSquare* pointToSquare(QPointF pt);
    ChessSquare* squareByIndex(int x, int y);
    ChessSquare* squareByAbbr(const QString& abbr);
    void move(ChessFigure* f, ChessSquare* toSquare);

public slots:
    void onFigurePick(DraggableRect* dr, QPointF pos);
    void onFigureMove(DraggableRect *dr, QPointF pos);
    void onFigureDrop(DraggableRect *dr, QPointF pos);
    void onBlink();
};

#endif // CHESSBOARD_H
