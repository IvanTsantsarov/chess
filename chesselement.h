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
    QGraphicsSimpleTextItem* mText = nullptr;
    QGraphicsSimpleTextItem* mTextAlt = nullptr;
    QGraphicsSimpleTextItem* mStatus = nullptr;
    QString mAbbr;
    ChessBoard* mBoard = nullptr;
public:
    ChessElement(ChessBoard* b);
    inline bool isWhite(){ return mIsWhite; }
    inline bool isBlack(){ return !mIsWhite; }
    virtual void changeFont(const QFont &fnt) { mFont = fnt; update(); };
    inline QGraphicsSimpleTextItem* text() { return mText; }
    inline QGraphicsSimpleTextItem* textAlt() { return mTextAlt; }
    inline const QString& abbr(){ return mAbbr; } ;
    virtual void update() = 0;
    void blink(bool is);
};

#endif // CHESSELEMENT_H
