#ifndef INFO_H
#define INFO_H

#include <QGraphicsRectItem>
#include <QGraphicsSceneMouseEvent>
#include <QObject>
#include <QGraphicsPixmapItem>

class Info : public QObject, public QGraphicsPixmapItem{
    Q_OBJECT
    Q_PROPERTY(QPointF pos READ pos WRITE setPos)
public:
    Info(QGraphicsItem *parent = NULL);

    void mousePressEvent(QGraphicsSceneMouseEvent *event);

signals:
    void clicked();

};

#endif // INFO_H
