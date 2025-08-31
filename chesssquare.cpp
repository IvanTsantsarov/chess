#include <QGraphicsItem>
#include <QFontMetricsF>
#include <QGraphicsScene>

#include "chesssquare.h"
#include "chessboard.h"
#include "chessfigure.h"

#define PEN_WIDTH 4
#define PEN_WIDTH_HALF (PEN_WIDTH/2)

#define STATUS_WIDTH 8
#define STATUS_WIDTH_HALF (STATUS_WIDTH/2)

#define COLOR_INITIAL QColor(0, 255, 0)
#define COLOR_DROP QColor(0, 0, 255)
#define COLOR_STRIKE QColor(255, 0, 0)
#define COLOR_FORBIDDEN QColor(0, 0, 0)

void ChessSquare::setPen(QColor col)
{
    mItem->setPen( QPen(col, PEN_WIDTH, Qt::SolidLine, Qt::SquareCap, Qt::MiterJoin) );
}


ChessSquare::ChessSquare(ChessBoard* b, int x, int y) :
    ChessElement(b),
    mX(x), mY(y)
{
    mIsWhite = mX & 1 ? mY & 1 : !(mY & 1);

    mItem = new QGraphicsRectItem();
    setPen( mIsWhite? mBoard->whiteColor() : mBoard->blackColor() );
    mItem->setBrush( QBrush(mIsWhite? mBoard->whiteColor() : mBoard->blackColor()) );
    mBoard->addItem(mItem);

    mItem->setZValue(Z_BOTTOM);

    mAbbrH = QChar(mX + 'A');
    mAbbrV = QChar((CHESS_SIDE_SQUARES - 1) - mY + '1');
    mAbbr = QString("%1%2").arg(mAbbrH).arg(mAbbrV);

    if( mY == (CHESS_SIDE_SQUARES-1)) {
        mText = new QGraphicsSimpleTextItem(mAbbrH);
        mText->setZValue(Z_BOTTOM);
        mBoard->addItem(mText);
    }

    if( !mX ) {
        mTextAlt = new QGraphicsSimpleTextItem(mAbbrV);
        mTextAlt->setZValue(Z_BOTTOM);
        mBoard->addItem(mTextAlt);
    }

    mStatusItem = new QGraphicsRectItem();
    mStatusItem->setZValue(Z_STATUS);
    mBoard->addItem(mStatusItem);
    clearStatus();
}

/*
QString u8str(uint symbol) {
    return QString::fromUcs4(&symbol, 1);
}
*/


void ChessSquare::update()
{
    QFont font = mFont;
    font.setPixelSize(mSize/5);

    if( mText ) {
        mText->setFont(font);
        QSizeF bb = mText->boundingRect().size();
        mText->setPos(mPos.x() + mSize - bb.width(), mPos.y() + mSize - bb.height());
    }

    if( mTextAlt ) {
        // QSizeF bb = mTextAlt->boundingRect().size();
        mTextAlt->setFont(font);
        mTextAlt->setPos(mPos.x(), mPos.y());
    }
}


void ChessSquare::resize(int x, int y, int sz)
{
    mItem->setRect(x + PEN_WIDTH_HALF, y + PEN_WIDTH_HALF, sz - PEN_WIDTH, sz - PEN_WIDTH);
    mStatusItem->setRect(x + STATUS_WIDTH_HALF, y + STATUS_WIDTH_HALF, sz - STATUS_WIDTH, sz - STATUS_WIDTH);
    mSize = sz;
    mPos = QPoint(x, y);

    update();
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
    mStatusItem->setVisible(false);
    mStatus = None;
}

void ChessSquare::setStatusStrike()
{
    mStatusItem->setVisible(true);
    mStatusItem->setPen(COLOR_STRIKE);
    mStatus = Strike;
}

void ChessSquare::setStatusDrop()
{
    mStatusItem->setVisible(true);
    mStatusItem->setPen(COLOR_DROP);
    mStatus = Drop;
}

void ChessSquare::setStatusForbidden()
{
    mStatusItem->setVisible(true);
    mStatusItem->setPen(COLOR_FORBIDDEN);
    mStatus = Forbidden;
}

void ChessSquare::setStatusFigure()
{
    if( mFigure ) {
        if( mFigure->hasAvailablePositions() ) {
            // mStatusItem->setText(u8str(0x1F796));
            mStatusItem->setVisible(true);
            mStatusItem->setPen(COLOR_INITIAL);
            mStatus = Initial;
        }else {
            setStatusForbidden();
        }
    }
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

    update();
}

QPointF ChessSquare::center()
{
    return rect().center();
}

QPointF ChessSquare::pos()
{
    return rect().topLeft();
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

void ChessSquare::setDropFlag()
{
    setPen( mBoard->selColor() );
    mItem->setZValue(Z_MIDDLE_UP);
}

void ChessSquare::clearDropFlag()
{
    setPen( mIsWhite? mBoard->whiteColor() : mBoard->blackColor() );
    mItem->setZValue(Z_MIDDLE);
}

void ChessSquare::blink(bool is)
{
    if( mStatus == Strike) {
        mStatusItem->setVisible(is);
    }
}
