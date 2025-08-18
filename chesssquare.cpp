#include "chesssquare.h"
#include <QGraphicsItem>

ChessSquare::ChessSquare(int x, int y, QGraphicsRectItem *item) :
    mX(x), mY(y), mItem(item), mIsWhite( (mX & 1) ? (mY & 1) : !(mY & 1) )
{

}

void ChessSquare::resize(int x, int y, int sz) {
    mItem->setRect(x, y, sz, sz);
}

QString ChessSquare::abr()
{
    return QString("%1%2").arg( QChar('A' + mX) ).arg(mY + 1);
}

QRectF ChessSquare::rect()
{
    return mItem->rect();
}
