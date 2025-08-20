#include "chesssquare.h"
#include "chessboard.h"
#include "chessfigure.h"

#include <QGraphicsItem>
#include <QGraphicsScene>

ChessSquare::ChessSquare(ChessBoard* b, int x, int y) :
    ChessElement(b),
    mX(x), mY(y)
{
    mIsWhite = mX & 1 ? mY & 1 : !(mY & 1);

    mItem = new QGraphicsRectItem();
    mBoard->addItem(mItem);

    mAbbrH = QChar(mX + 'A');
    mAbbrV = QChar((CHESS_SIDE_SQUARES - 1) - mY + '1');
    mAbbr = QString("%1%2").arg(mAbbrH).arg(mAbbrV);

    if( mY == (CHESS_SIDE_SQUARES-1)) {
        mText1 = new QGraphicsSimpleTextItem(mAbbrH);
        mBoard->addItem(mText1);
    }

    if( !mX ) {
        mText2 = new QGraphicsSimpleTextItem(mAbbrV);
        mBoard->addItem(mText2);
    }
}

void ChessSquare::resize(int x, int y, int sz) {
    mItem->setRect(x, y, sz, sz);

    if( mText1 ) {
        QSizeF bb = mText1->boundingRect().size();
        mText1->setPos(x + sz - bb.width(), y + sz - bb.height());
    }

    if( mText2 ) {
        QSizeF bb = mText2->boundingRect().size();
        mText2->setPos(x, y);
    }
}

QRectF ChessSquare::rect()
{
    return mItem->rect();
}

ChessSquare *ChessSquare::up() { return mBoard->squareByIndex( mX, mY-1); }
ChessSquare *ChessSquare::down() { return mBoard->squareByIndex( mX, mY+1); }
ChessSquare *ChessSquare::left(){ return mBoard->squareByIndex( mX-1, mY); }
ChessSquare *ChessSquare::right(){ return mBoard->squareByIndex( mX+1, mY); }
ChessSquare *ChessSquare::uleft() { return mBoard->squareByIndex( mX-1, mY-1); }
ChessSquare *ChessSquare::uright(){ return mBoard->squareByIndex( mX+1, mY-1); }
ChessSquare *ChessSquare::dleft(){ return mBoard->squareByIndex( mX-1, mY+1); }
ChessSquare *ChessSquare::dright(){ return mBoard->squareByIndex( mX+1, mY+1); }

bool ChessSquare::attackable(ChessFigure *byFigure)
{
    if( isEmpty() ) {
        return false;
    }

    return figure()->isEnemy(byFigure);
}

bool ChessSquare::available(ChessFigure *forFigure)
{
    return isEmpty() || attackable(forFigure);
}
