#ifndef CHESSBOARD_H
#define CHESSBOARD_H

#include <QGraphicsScene>
#include <QMap>

class ChessSquare;
class ChessFigure;

#define CHESS_SIDE_SQUARES 8

#define CHESS_FIGURES_TEAMS 2
#define CHESS_FIGURES_TEAM_COUNT (CHESS_SIDE_SQUARES * 2)
#define CHESS_FIGURES_COUNT (CHESS_FIGURES_TEAM_COUNT * CHESS_FIGURES_TEAMS)


class ChessBoard : public QGraphicsScene
{
    QVector<QVector<ChessSquare*>> mSquares;
    QMap<QString, ChessSquare*> mSquaresAbr;

    QVector<QVector<ChessFigure*>> mFigures;
    QMap<QString, ChessFigure*> mFiguresAbr;

    QBrush mBrushW = QBrush(Qt::white);
    QBrush mBrushB = QBrush(Qt::black);
    QPen mPenW = QPen(Qt::white);
    QPen mPenB = QPen(Qt::black);

public:
    explicit ChessBoard(QObject *parent, QColor blackColor = Qt::black);
    void resize(int sideSize);
    void settleFigure(const QString& figureAbr, const QString& squareAbr);
    void settleBoard();
};

#endif // CHESSBOARD_H
