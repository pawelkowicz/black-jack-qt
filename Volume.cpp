#include "Volume.h"
#include "Game.h"
#include "qaudiooutput.h"
#include <QCursor>

extern Game *game;


Volume::Volume(QGraphicsItem *parent)
{
    QPixmap pixmap;


    pixmap = QPixmap(":/icons/volume2.png");



    QSize newSize(30, 30);
    QPixmap scaledPixmap = pixmap.scaled(newSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);


    setPixmap(scaledPixmap);

    volume = true;

    setPos(game->width()-boundingRect().width()-10, 15);

    setCursor(Qt::PointingHandCursor);
}

void Volume::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    QPixmap pixmap;
    QSize newSize(30, 30);
    if(volume==true){
        volume=false;
        pixmap = QPixmap(":/icons/mute2.png");
        game->music->stop();
        game->chipAudioOutput->setMuted(1);
        game->cardDealAudioOutput->setMuted(1);
        game->isMuted = true;
    } else if(volume==false){
        volume=true;
        pixmap = QPixmap(":/icons/volume2.png");
        game->music->play();
        game->chipAudioOutput->setMuted(0);
        game->cardDealAudioOutput->setMuted(0);
        game->isMuted = false;
    }
    QPixmap scaledPixmap = pixmap.scaled(newSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    setPixmap(scaledPixmap);
}

void Volume::setMute()
{
    QPixmap pixmap;

    volume=false;
    pixmap = QPixmap(":/icons/mute2.png");
    game->music->stop();
    game->chipAudioOutput->setMuted(1);
    game->cardDealAudioOutput->setMuted(1);
    QSize newSize(30, 30);
    QPixmap scaledPixmap = pixmap.scaled(newSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);


    setPixmap(scaledPixmap);
}

bool Volume::getVolume()
{
    return volume;
}
