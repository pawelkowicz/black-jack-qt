#ifndef VOLUME_H
#define VOLUME_H

#include <QGraphicsRectItem>
#include <QGraphicsSceneMouseEvent>
#include <QObject>
#include <QGraphicsPixmapItem>


class Volume: public QObject, public QGraphicsPixmapItem{
    Q_OBJECT
    Q_PROPERTY(QPointF pos READ pos WRITE setPos)
public:
    Volume(QGraphicsItem *parent = NULL);

    void mousePressEvent(QGraphicsSceneMouseEvent *event);

    void setMute();

    bool getVolume();

signals:
    void clicked();
private:
    bool volume;
};

#endif // VOLUME_H
