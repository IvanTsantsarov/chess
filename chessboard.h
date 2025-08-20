#ifndef CHESSBOARD_H
#define CHESSBOARD_H

#include <QGraphicsScene>
#include <QMap>

class ChessSquare;
class ChessFigure;

class ChessBoard : public QGraphicsScene
{
    QVector<QVector<ChessSquare*>> mSquares;
    QMap<QString, ChessSquare*> mSquaresAbbr;

    QVector<QVector<ChessFigure*>> mFigures;
    QMap<QString, ChessFigure*> mFiguresAbbr;

    QBrush mBrushW = QBrush(Qt::white);
    QBrush mBrushB = QBrush(Qt::black);
    QPen mPenW = QPen(Qt::white);
    QPen mPenB = QPen(Qt::black);

public:
    explicit ChessBoard(QObject *parent, QColor blackColor = Qt::black);
    void setFont(const QFont &fnt);
    void resize(int sideSize);
    void settleFigure(const QString& figureAbr, const QString& squareAbr);
    void settleBoard();

    ChessSquare* squareByIndex(int x, int y);
    ChessSquare* squareByAbbr(const QString& abbr);
};

#endif // CHESSBOARD_H
