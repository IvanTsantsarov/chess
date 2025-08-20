#include <QGraphicsSimpleTextItem>
#include <QFont>

#include "chessfigure.h"
#include "chesssquare.h"
#include "chessboard.h"

#define WHITE_KING_UNICODE 0x2654

void ChessFigure::availablePositionsIncremental(ChessPositions &positions, int dx, int dy)
{
    int x = square()->x() + dx;
    int y = square()->y() + dy;
    ChessSquare* s = mBoard->squareByIndex(x, y);

    while(s) {

        if( s->isEmpty() ) {
            positions.append(s);

        }else {
            if( s->figure()->isEnemy(this) ) {
                positions.append(s);
            }
            break;
        }

        x += dx;
        y += dy;
        s = mBoard->squareByIndex(x, y);
    }
}

void ChessFigure::availableDiagonals(ChessPositions &positions)
{
    availablePositionsIncremental(positions, -1, -1);
    availablePositionsIncremental(positions, -1, +1);
    availablePositionsIncremental(positions, +1, +1);
    availablePositionsIncremental(positions, +1, -1);
}

void ChessFigure::availableStraights(ChessPositions &positions)
{
    availablePositionsIncremental(positions, -1, 0);
    availablePositionsIncremental(positions, +1, 0);
    availablePositionsIncremental(positions, 0, +1);
    availablePositionsIncremental(positions, 0, -1);
}

ChessFigure::ChessFigure(ChessBoard* b, Type t, bool isW , int i) :
    ChessElement(b), mType(t), mIndex(i)
{
    mIsWhite = isW;
    int code = WHITE_KING_UNICODE + static_cast<int>(t);
    if( !mIsWhite ) {
        code += FIGURE_TYPES_COUNT;
    }

    mText1 = new QGraphicsSimpleTextItem(QChar(code));

    QChar color = mIsWhite ? 'W' : 'B';

    switch (mType) {
    case Type::King: mAbbr = QString( "%1%2" ).arg(color).arg('K'); break;
    case Type::Queen: mAbbr = QString( "%1%2" ).arg(color).arg('Q');  break;
    case Type::Rook: mAbbr = QString( "%1%2%3" ) .arg(color).arg('R').arg(mIndex); break;
    case Type::Bishop: mAbbr = QString( "%1%2%3" ) .arg(color).arg('B').arg(mIndex); break;
    case Type::Knight: mAbbr = QString( "%1%2%3" ) .arg(color).arg('K').arg(mIndex); break;
    case Type::Pawn: mAbbr = QString( "%1%2%3" ) .arg(color).arg('P').arg(mIndex); break;
    }


    // Make it draggable
    mText1->setFlag(QGraphicsItem::ItemIsMovable, true);

    // Optional: allow selection with mouse
    mText1->setFlag(QGraphicsItem::ItemIsSelectable, true);
}

void ChessFigure::settle(ChessSquare *s)
{
    mSquare = s;
    s->setFigure(this);
    update();
}

void ChessFigure::setFont(const QFont &fnt)
{
    ChessElement::setFont(fnt);
    update();
}

void ChessFigure::update()
{
    if( mSquare ) {
        QRectF r = mSquare->rect();
        float h = r.height();
        mFont.setPixelSize(h);
        mText1->setFont( mFont );
        mText1->setPos(r.topLeft());
    }
}

