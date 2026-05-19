#include "Bet.h"
#include "qfont.h"

Bet::Bet(QGraphicsItem *parent): QGraphicsTextItem(parent)
{
    bet = 0;

    setPlainText(QString(("Bet: ") + QString::number(bet) + "$"));
    setDefaultTextColor(Qt::white);
    setFont(QFont("times", 20));
}

void Bet::addBet(int value)
{
    bet+=value;
    setPlainText(QString(("Bet: ") + QString::number(bet) + "$"));
}

void Bet::removeBet(int value)
{
    bet-=value;
    setPlainText(QString(("Bet: ") + QString::number(bet) + "$"));
}

int Bet::getBet()
{
    return bet;
}
