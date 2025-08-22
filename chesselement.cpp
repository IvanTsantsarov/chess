#include <QGraphicsSimpleTextItem>
#include <QDateTime>

#include "chesselement.h"

ChessElement::ChessElement(ChessBoard *b) :  mBoard(b) {}

void ChessElement::blink(bool is)
{
    if( !mStatus->text().isEmpty() ) {
        mStatus->setVisible( is );
    }
}
