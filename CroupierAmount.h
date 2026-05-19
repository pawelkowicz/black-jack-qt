#ifndef CROUPIERAMOUNT_H
#define CROUPIERAMOUNT_H

#include "qgraphicsitem.h"

class CroupierAmount: public QGraphicsTextItem{
public:
    CroupierAmount(QGraphicsItem* parent = 0);
    void setCroupierAmount(int value, bool show);
    int getCroupierAmount();
private:
    int croupierAmount;

};

#endif // CROUPIERAMOUNT_H
