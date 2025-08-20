#ifndef CHESSELEMENT_H
#define CHESSELEMENT_H

#include <QFont>

class QGraphicsSimpleTextItem;
class ChessBoard;

class ChessElement
{
protected:
    bool mIsWhite = false;
    QFont mFont;
    QGraphicsSimpleTextItem* mText1 = nullptr;
    QGraphicsSimpleTextItem* mText2 = nullptr;
    QString mAbbr;
    ChessBoard* mBoard = nullptr;
public:
    ChessElement(ChessBoard* b);
    inline bool isWhite(){ return mIsWhite; }
    virtual void setFont(const QFont &fnt) { mFont = fnt; };
    inline QGraphicsSimpleTextItem* text() { return mText1; }
    inline QGraphicsSimpleTextItem* textAlt() { return mText2; }
    inline const QString& abbr(){ return mAbbr; } ;
    virtual void update() = 0;
};

#endif // CHESSELEMENT_H
