#ifndef PLAYERAMOUNT_H
#define PLAYERAMOUNT_H


#include <QGraphicsTextItem>

class PlayerAmount: public QGraphicsTextItem{
public:
    PlayerAmount(QGraphicsItem* parent = 0);
    void setPlayerAmount(int value);
    int getPlayerAmount();
private:
    int playerAmount;

};

#endif // PLAYERAMOUNT_H
