#ifndef BET_H
#define BET_H

#include <QGraphicsTextItem>

class Bet: public QGraphicsTextItem{
public:
    Bet(QGraphicsItem* parent = 0);
    void addBet(int value);
    void removeBet(int value);
    int getBet();
private:
    double bet;

};

#endif // BET_H
