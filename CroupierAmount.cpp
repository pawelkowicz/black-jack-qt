#include "CroupierAmount.h"
#include "qfont.h"

CroupierAmount::CroupierAmount(QGraphicsItem *parent): QGraphicsTextItem(parent)
{
    croupierAmount = 0;

    setPlainText("???");
    setDefaultTextColor(Qt::white);
    setFont(QFont("times", 20));
}

void CroupierAmount::setCroupierAmount(int value, bool show)
{
    croupierAmount=value;
    if(show) setPlainText(QString::number(croupierAmount));
}


int CroupierAmount::getCroupierAmount()
{
    return croupierAmount;
}
