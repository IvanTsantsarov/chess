#include <QGraphicsSimpleTextItem>
#include <QFont>

#include "chessfigure.h"
#include "chesssquare.h"

ChessFigure::ChessFigure(Type t, bool isW , int i) :
    mType(t), mIsWhite(isW), mIndex(i)
{
    QString code = 0;

    switch (mType) {
    case Type::King: code = isW ? QChar(0x2654) : QChar(0x265A); break;
    case Type::Queen: code = isW ? QChar(0x2655) : QChar(0x265B); break;
    case Type::Rook: code = isW ? QChar(0x2656) : QChar(0x265C); break;
    case Type::Bishop: code = isW ? QChar(0x2657) : QChar(0x265D); break;
    case Type::Knight: code = isW ? QChar(0x2658) : QChar(0x265E); break;
    case Type::Pawn: code = isW ? QChar(0x2659) : QChar(0x265F); break;
    }

    mItem = new QGraphicsSimpleTextItem(code);
}

void ChessFigure::settle(ChessSquare *s)
{
    mSquare = s;
    s->setFigure(this);
    resize();
}

QString ChessFigure::abr()
{
    QChar code;
    QChar color = mIsWhite ? 'W' : 'B';

    switch (mType) {
    case Type::King: return QString( "%1%2" ).arg(color).arg('K');
    case Type::Queen: return QString( "%1%2" ).arg(color).arg('Q');
    case Type::Rook: code = 'R'; break;
    case Type::Bishop: code = 'B'; break;
    case Type::Knight: code = code = 'K'; break;
    case Type::Pawn: code = code = 'P'; break;
    }

    return QString( "%1%2%3" ) .arg(color).arg(code).arg(mIndex);
}

void ChessFigure::resize()
{
    //QFont f("Times", 10, QFont::Bold);
    //QFont f("Helvetica [Cronyx]", 12);
    //setFont(f);
    QFont f("DejaVu Sans", 10, QFont::Normal);

    //QFont f = mItem->font();

    if( mSquare ) {
        QRectF r = mSquare->rect();
        float h = r.height();
        f.setPixelSize(h);
        mItem->setFont( f );
        mItem->setPos(r.topLeft());
    }
}
