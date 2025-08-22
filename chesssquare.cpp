#include "chesssquare.h"
#include "chessboard.h"
#include "chessfigure.h"

#include <QGraphicsItem>
#include <QGraphicsScene>

QString u8str(uint symbol) {
    return QString::fromUcs4(&symbol, 1);
}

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
        mText = new QGraphicsSimpleTextItem(mAbbrH);
        mBoard->addItem(mText);
    }

    if( !mX ) {
        mTextAlt = new QGraphicsSimpleTextItem(mAbbrV);
        mBoard->addItem(mTextAlt);
    }

    mStatus = new QGraphicsSimpleTextItem();
    mBoard->addItem(mStatus);
}

void ChessSquare::resize(int x, int y, int sz) {
    mItem->setRect(x, y, sz, sz);

    if( mText ) {
        QSizeF bb = mText->boundingRect().size();
        mText->setPos(x + sz - bb.width(), y + sz - bb.height());
    }

    if( mTextAlt ) {
        // QSizeF bb = mTextAlt->boundingRect().size();
        mTextAlt->setPos(x, y);
    }

    mStatus->setPos(x, y);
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

void ChessSquare::clearStatus()
{
    mStatus->setText("");
}

void ChessSquare::setStatusStrike()
{
    mStatus->setText(u8str(0x1F3AF));
}

void ChessSquare::setStatusDrop()
{
    mStatus->setText(u8str(0x1F78B));
}

void ChessSquare::setStatusForbidden()
{
    mStatus->setText(u8str(0x1F6C7));
}

void ChessSquare::desideStatus(ChessFigure *pretendingFigure)
{
    if( mFigure ) {
        if( mFigure->isEnemy(pretendingFigure) ) {
            setStatusStrike();
        }else {
            setStatusForbidden();
        }
    }else {
        setStatusDrop();
    }
}

QPointF ChessSquare::center()
{
    return rect().center();
}

int ChessSquare::distanceSqared(ChessSquare *toSquare)
{
    int dx = mX - toSquare->mX;
    int dy = mY - toSquare->mY;
    return dx*dx + dy*dy;
}

float ChessSquare::distanceSqared(const QPointF &pt)
{
    QPointF d = center() - pt;
    return d.x()*d.x() + d.y()*d.y();
}
