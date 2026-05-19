#ifndef TOKEN_H
#define TOKEN_H

#include <QGraphicsRectItem>
#include <QObject>
#include <QGraphicsPixmapItem>
#include <QGraphicsSceneMouseEvent>


class Token: public QObject, public QGraphicsPixmapItem{
    Q_OBJECT
    Q_PROPERTY(QPointF pos READ pos WRITE setPos) // do animacji

public:
    int value;

    Token(int w);

    bool isMovedFromDeck;
private:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

};

#endif // TOKEN_H
