#include "Money.h"
#include "qfont.h"
#include "qtimer.h"
#include "Game.h"

extern Game *game;

Money::Money(QGraphicsItem *parent): QGraphicsTextItem(parent)
{
    money = 0;

    setPlainText(QString(("Money: ") + QString::number(money) + "$"));
    setDefaultTextColor(Qt::white);
    setFont(QFont("times", 20));
}

void Money::addMoney(double value)
{
    money+=value;
    setPlainText(QString(("Money: ") + QString::number(money) + "$"));
}

void Money::removeMoney(double value)
{
    if(money>=value){
        money-=value;
        setPlainText(QString(("Money: ") + QString::number(money) + "$"));
    }
}

int Money::getMoney()
{
    return money;
}

void Money::setMoney(double value)
{
    //int diff = value-money;
    money=value;
    setPlainText(QString(("Money: ") + QString::number(money) + "$"));
    //setPlainText(QString("Money: ") + QString::number(money) + QString(" + ") + QString::number(diff) + QString(" $") );

    // QTimer::singleShot(1000, [=]() {
    //     setPlainText(QString("Money: ") + QString::number(money));
    //     game->money->setX(game->width()/2-boundingRect().width()/2);

    // });
}
