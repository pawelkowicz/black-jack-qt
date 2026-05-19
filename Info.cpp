#include "Info.h"
#include <QCursor>
#include <QDesktopServices>
#include <QUrl>

Info::Info(QGraphicsItem *parent)
{
    QPixmap pixmap;


    pixmap = QPixmap(":/icons/info.png");



    QSize newSize(28, 28);
    QPixmap scaledPixmap = pixmap.scaled(newSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);


    setPixmap(scaledPixmap);


    setPos(10, 15);

    setCursor(Qt::PointingHandCursor);
}

void Info::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
   QDesktopServices::openUrl(QUrl("https://blackjack.ct8.pl/"));
}
