#include "PlayerAmount.h"
#include "qfont.h"

PlayerAmount::PlayerAmount(QGraphicsItem *parent): QGraphicsTextItem(parent)
{
    playerAmount = 0;

    setPlainText(QString::number(playerAmount));
    setDefaultTextColor(Qt::white);
    setFont(QFont("times", 20));
}

void PlayerAmount::setPlayerAmount(int value)
{
    playerAmount=value;
    setPlainText(QString::number(playerAmount));
}

int PlayerAmount::getPlayerAmount()
{
    return playerAmount;
}
