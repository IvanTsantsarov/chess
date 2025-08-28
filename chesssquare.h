#ifndef CHESSSQUARE_H
#define CHESSSQUARE_H

#include <QString>
#include <QRectF>

#include "chesselement.h"
#include "chessdefines.h"

class QGraphicsScene;
class QGraphicsRectItem;
class ChessFigure;

class ChessSquare : public ChessElement
{
    const int mX;
    const int mY;
    QGraphicsRectItem* mItem = nullptr;
    QGraphicsRectItem* mStatusItem = nullptr;
    ChessFigure* mFigure = nullptr;
    QChar mAbbrH, mAbbrV;

    void setPen(QColor col);

    enum Status {
        None = 0,
        Initial = 1,
        Drop = 2,
        Strike = 3,
        Forbidden = 4
    };

    Status mStatus = None;
    int mSize = 0;
    QPoint mPos;

public:

    void update();

    inline QChar abbrH(){ return mAbbrH; }
    inline QChar abbrV(){ return mAbbrV; }

    ChessSquare( ChessBoard *b, int x, int y);

    inline int x(){ return mX; }
    inline int y(){ return mY; }
    inline int y_chess(){ return CHESS_SIDE_SQUARES - 1 - mY; }

    inline int xc(){ return mX + 'a'; }
    inline int xcc(){ return mX + 'A'; }
    inline int yc(){ return mY + '1'; }
    inline bool isBlack(){ return !mIsWhite; }
    void resize(int x, int y, int sz);
    inline ChessFigure* figure(){ return mFigure; }
    inline bool isEmpty() { return nullptr == mFigure; }
    void setFigure(ChessFigure* f){ mFigure = f; }

    QRectF rect();

    ChessSquare* up();
    ChessSquare* down();
    ChessSquare* left();
    ChessSquare* right();
    ChessSquare* uleft();
    ChessSquare* uright();
    ChessSquare* dleft();
    ChessSquare* dright();

    bool attackable(ChessFigure* byFigure);
    bool available(ChessFigure *forFigure);

    void clearStatus();
    void setStatusStrike();
    void setStatusDrop();
    void setStatusForbidden();
    void setStatusFigure();
    void desideStatus(ChessFigure* pretendingFigure);
    QPointF center();
    QPointF pos();
    int distanceSqared(ChessSquare* toSquare);
    float distanceSqared(const QPointF& pt);

    void setDropFlag();
    void clearDropFlag();

    void blink(bool is);

};

#endif // CHESSSQUARE_H
