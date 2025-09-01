#ifndef CHESSELEMENT_H
#define CHESSELEMENT_H

#include <QFont>

class QGraphicsSimpleTextItem;
class QGraphicsRectItem;
class ChessBoard;

class ChessElement
{
protected:
    bool mIsBlack = false;
    QFont mFont;
    QGraphicsSimpleTextItem* mText = nullptr;
    QGraphicsSimpleTextItem* mTextAlt = nullptr;
    QString mAbbr;
    ChessBoard* mBoard = nullptr;
public:
    ChessElement(ChessBoard* b);
    inline bool isWhite(){ return !mIsBlack; }
    inline bool isBlack(){ return mIsBlack; }

    virtual void changeFont(const QFont &fnt) { mFont = fnt; update(); };
    inline QGraphicsSimpleTextItem* text() { return mText; }
    inline QGraphicsSimpleTextItem* textAlt() { return mTextAlt; }
    inline const QString& abbr(){ return mAbbr; } ;
    virtual void update() = 0;
    void blink(bool is);
};

#endif // CHESSELEMENT_H
