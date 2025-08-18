#ifndef CHESSFIGURE_H
#define CHESSFIGURE_H


#include <QString>

class ChessSquare;
class QGraphicsSimpleTextItem;

class ChessFigure
{
    QGraphicsSimpleTextItem* mItem = nullptr;
public:
    typedef enum FigureType{
        Pawn = 0,
        Rook = 1,
        Knight = 2,
        Bishop = 3,
        Queen = 4,
        King = 5
    } Type;

private:
    Type mType;
    bool mIsWhite = false;
    int mIndex = 0;
    ChessSquare* mSquare = nullptr;
public:
    ChessFigure(Type t, bool isW, int i = 0 );
    inline QGraphicsSimpleTextItem* item() { return mItem; }
    QString abr();

    void settle(ChessSquare* s);
    void resize();
};

#endif // CHESSFIGURE_H
