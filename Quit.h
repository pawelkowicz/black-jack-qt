#ifndef QUIT_H
#define QUIT_H

#include <QGraphicsRectItem>
#include <QGraphicsSceneMouseEvent>
#include <QObject>
#include <QGraphicsPixmapItem>


class Quit : public QObject, public QGraphicsPixmapItem{
    Q_OBJECT
    Q_PROPERTY(QPointF pos READ pos WRITE setPos)
public:
    Quit(QGraphicsItem *parent = NULL);

    void mousePressEvent(QGraphicsSceneMouseEvent *event);

signals:
    void clicked();

};


#endif // QUIT_H
