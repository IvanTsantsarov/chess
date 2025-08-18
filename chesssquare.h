#ifndef CHESSSQUARE_H
#define CHESSSQUARE_H

#include <QString>
#include <QRectF>

class QGraphicsRectItem;

class ChessFigure;

class ChessSquare {
    int mX = 0, mY = 0;
    QGraphicsRectItem* mItem = nullptr;
    const bool mIsWhite;
    ChessFigure* mFigure = nullptr;


public:
    ChessSquare(int x, int y, QGraphicsRectItem* item);
    inline int x(){ return mX; }
    inline int y(){ return mY; }
    inline int xc(){ return mX + 'a'; }
    inline int xcc(){ return mX + 'A'; }
    inline int yc(){ return mY + '1'; }
    inline bool isWhite(){ return mIsWhite; }
    inline bool isBlack(){ return !mIsWhite; }
    void resize(int x, int y, int sz);
    inline ChessFigure* figure(){ return mFigure; }
    inline bool isEmpty() { return nullptr == mFigure; }
    void setFigure(ChessFigure* f){ mFigure = f; }
    QString abr();
    QRectF rect();
};

#endif // CHESSSQUARE_H
