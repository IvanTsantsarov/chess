#include <QGraphicsSimpleTextItem>
#include <QPropertyAnimation>
#include <QFont>

#include "chessfigure.h"
#include "chesssquare.h"
#include "chessboard.h"
#include "logic.h"

#define WHITE_KING_UNICODE 0x2654


ChessFigure::ChessFigure(ChessBoard* b, FigureRole t, bool isW , int i) :
    ChessElement(b),
    DraggableRect( QChar(isW ? WHITE_KING_UNICODE + static_cast<int>(t): WHITE_KING_UNICODE + static_cast<int>(t) + FIGURE_TYPES_COUNT)),
    mRole(t), mIndex(i)
{
    mIsWhite = isW;
    zUp(false);

    mBoard->addItem(this); // add to the scene
    setBrush(mIsWhite ? QBrush(Qt::white) : QBrush(Qt::black) );
    setPen(!mIsWhite ? QPen(Qt::white) : QPen(Qt::black) );
}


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



void ChessFigure::settle(ChessSquare *onSquare)
{
    setVisible(true);

    if( mText ) {
        mText->setVisible(true);
    }

    if( mTextAlt ) {
        mTextAlt->setVisible(true);
    }

    mSquare = onSquare;
    onSquare->setFigure(this);

    update();
}

void ChessFigure::exit()
{
    mSquare->setFigure(nullptr);
    mSquare = nullptr;

    setVisible(false);

    if( mText ) {
        mText->setVisible(false);
    }

    if( mTextAlt ) {
        mTextAlt->setVisible(false);
    }
}

int ChessFigure::updateAvailablePositions(bool showOnTheBoard)
{
    mAvailablePositions.clear();

    // everythink done in the constructor
    Logic l(this);

    if( showOnTheBoard ) {
        availablePositionsChangeStatus();
    }

    return mAvailablePositions.count();
}

void ChessFigure::availablePositionsChangeStatus()
{
    foreach(ChessSquare* s, mAvailablePositions) {
        s->desideStatus(this);
    }
}

void ChessFigure::clearAvailabePositions()
{
    foreach(ChessSquare* s, mAvailablePositions) {
        s->clearStatus();
    }

    mAvailablePositions.clear();
}

ChessSquare *ChessFigure::closestAvailableSquare(ChessSquare *toSquare)
{
    ChessSquare *closestSquare = nullptr;
    int minDistance = INT_MAX;
    foreach(ChessSquare* s, mAvailablePositions) {
        int d = s->distanceSqared(toSquare);
        if( d < minDistance ) {
            closestSquare = s;
            minDistance = d;
        }
    }

    return closestSquare;
}

ChessSquare *ChessFigure::closestAvailableSquare(const QPointF& toPoint)
{
    ChessSquare *closestSquare = nullptr;
    float minDistance = static_cast<float>(INT_MAX);
    foreach(ChessSquare* s, mAvailablePositions) {
        float d = s->distanceSqared(toPoint);
        if( d < minDistance ) {
            closestSquare = s;
            minDistance = d;
        }
    }

    return closestSquare;
}

ChessSquare *ChessFigure::randomAvailablePosition()
{
    int count = mAvailablePositions.count();
    if( !count) {
        return nullptr;
    }

    int index = (mAvailablePositions.count()-1) * rand() / RAND_MAX;
    return mAvailablePositions[index];
}

void ChessFigure::availablePositionsFromSquares(uint16_t *squares, int count)
{
    mAvailablePositions.clear();
    mAvailablePositions.reserve(count);
    for( auto i = 0; i < count; i ++) {
        uint8_t pos = squares[i] >> 8;
        int x = pos & 0x7;
        int y = pos >> 3;
        ChessSquare* s = board()->squareByAbbr(QString("%1%2").arg(QChar('A' + x)).arg(QChar('1' + y)));
        mAvailablePositions.append(s);
    }
}

QPropertyAnimation* ChessFigure::animateToPosition(QPointF pt)
{
    QPropertyAnimation* anim = new QPropertyAnimation(this, "pos");
    anim->setDuration(400);
    anim->setEasingCurve(QEasingCurve::Type::OutQuart);
    anim->setStartValue(pos());
    anim->setEndValue(pt);
    anim->start(QAbstractAnimation::DeleteWhenStopped);
    return anim;
}

void ChessFigure::zUp(bool is)
{
    if( is ) {
        setZValue(Z_FIGURE_UP);
    }else {
        setZValue(Z_FIGURE);
    }
}

void ChessFigure::update()
{
    if( mSquare ) {
        QRectF r = mSquare->rect();
        float h = r.height();
        if( h <= 0 ) {
            return;
        }
        mFont.setPixelSize(h);
        DraggableRect::setFont( mFont );
        setPos(r.topLeft());
    }
}

