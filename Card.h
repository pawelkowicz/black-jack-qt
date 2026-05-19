#ifndef CARD_H
#define CARD_H

#include <QGraphicsRectItem>
#include <QObject>
#include <QGraphicsPixmapItem>
#include <QGraphicsSceneMouseEvent>


class Card: public QObject, public QGraphicsPixmapItem{
    Q_OBJECT
    Q_PROPERTY(QPointF pos READ pos WRITE setPos) // do animacji

public:
    QString value;

    Card(QString w);

private:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

};

#endif // CARD_H
