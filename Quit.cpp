#include "Quit.h"
#include <QCursor>
#include <Game.h>

extern Game *game;

Quit::Quit(QGraphicsItem *parent)
{
    QPixmap pixmap;


    pixmap = QPixmap(":/icons/quit3.png");



    QSize newSize(28, 28);
    QPixmap scaledPixmap = pixmap.scaled(newSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);


    setPixmap(scaledPixmap);


    setPos(10, 15);

    setCursor(Qt::PointingHandCursor);
}

void Quit::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    game->resetGame();
}
