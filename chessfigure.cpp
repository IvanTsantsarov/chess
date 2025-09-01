#include <QGraphicsSimpleTextItem>
#include <QPropertyAnimation>
#include <QFont>

#include "chessfigure.h"
#include "chesssquare.h"
#include "chessboard.h"
#include "logic.h"

#define WHITE_KING_UNICODE 0x2654


ChessFigure::ChessFigure(ChessBoard* b, FigureRole r, QChar imageLetter, bool isB, int i) :
    ChessElement(b),
    DraggableRect( QString("://res/%1%2.svg").arg(isB ? "B" : "W").arg(imageLetter) ),
    mRole(r), mIndex(i)
{
    mIsBlack = isB;

    switch(r) {
    case FigureRole::Rook: mId = i ? LogicIndex::WRR : LogicIndex::WRL; break;
    case FigureRole::Knight: mId = i ? LogicIndex::WKR : LogicIndex::WKL; break;
    case FigureRole::Bishop: mId = i ? LogicIndex::WBR : LogicIndex::WBL; break;
    case FigureRole::King: mId = LogicIndex::WK; break;
    case FigureRole::Queen: mId = LogicIndex::WQ; break;
    case FigureRole::Pawn: mId = static_cast<LogicIndex>(CHESS_SIDE_SQUARES + mIndex); break;
    }

    if( isB ) {
        mId = static_cast<LogicIndex>(mId + CHESS_FIGURES_TEAM_COUNT);
    }

    zUp(false);

    mBoard->addItem(this); // add to the scene
    // setBrush(mIsWhite ? QBrush(Qt::white) : QBrush(Qt::black) );
    // setPen(!mIsWhite ? QPen(Qt::white) : QPen(Qt::black) );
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

    mSquarePrev = mSquare;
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

bool ChessFigure::back()
{
    if( !mSquarePrev ) {
        return false;
    }

    settle(mSquarePrev);
    return true;
}

int ChessFigure::updateAvailablePositions(bool showOnTheBoard)
{
    LogicIndex idx = static_cast<LogicIndex>(mId);
    LogicBoard* logicBoard = board()->logicBoard();
    int count = logicBoard->availableMovesCount(idx);
    mAvailablePositions.clear();
    mAvailablePositions.reserve(count);

    for( int i = 0; i < count; i ++) {
        LogicSquare pos = logicBoard->availableMove(idx, static_cast<LogicIndex>(i));
        int x = POS_X(pos);
        int y = POS_Y(pos);
        ChessSquare* s = board()->squareByAbbr(QString("%1%2").arg(QChar('A' + x)).arg(QChar('1' + y)));
        mAvailablePositions.append(s);
    }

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

int ChessFigure::value()
{
    switch(mRole) {
    case King: return 100;
    case Queen: return 9;
    case Rook: return 5;
    case Bishop:
    case Knight:
        return 3;
    case Pawn:
        return 1;
    }

    return 0;
}

void ChessFigure::update()
{
    if( mSquare ) {
        QRectF r = mSquare->rect();
        QRectF br = boundingRect();
        float s = r.size().width()/ br.size().width();
        setPos(r.topLeft());
        setScale( s );
    }
}

