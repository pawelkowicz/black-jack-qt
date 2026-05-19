#ifndef MONEY_H
#define MONEY_H

#include <QGraphicsTextItem>

class Money: public QGraphicsTextItem{
public:
    Money(QGraphicsItem* parent = 0);
    void addMoney(double value);
    void removeMoney(double value);
    int getMoney();
    void setMoney(double value);
private:
    double money;

};


#endif // MONEY_H
