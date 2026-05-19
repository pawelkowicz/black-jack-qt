#include "Button.h"
#include "qbrush.h"
#include "qpen.h"
#include <QGraphicsTextItem>
#include <QCursor>
#include <QFont>


Button::Button(QString name, QGraphicsItem *parent) : QGraphicsRectItem(parent)
{
    setRect(0,0,200,50);
    // QBrush brush;
    // brush.setStyle(Qt::SolidPattern);
    // brush.setColor(Qt::darkCyan);
    // setBrush(brush);

    //setPen(Qt::NoPen);

    text = new QGraphicsTextItem(name, this);


    QFont font;
    //font.setBold(true);
    font.setPixelSize(15);
    //font.setFamily("Istok Web");

    text->setFont(font);

    int xPos = rect().width()/2 - text->boundingRect().width()/2;
    int yPos = rect().height()/2 - text->boundingRect().height()/2;

    text->setPos(xPos, yPos);

    text->setDefaultTextColor(Qt::white);

    setCursor(Qt::PointingHandCursor);

    setAcceptHoverEvents(true);
}

void Button::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    emit clicked();
}

void Button::hoverEnterEvent(QGraphicsSceneHoverEvent *event)
{

    // QBrush brush;
    // brush.setStyle(Qt::SolidPattern);
    // brush.setColor(Qt::cyan);
    // setBrush(brush);
    isHovered = true; // Kursor wszedł na przycisk
    update();         // Wymuszenie odświeżenia wyglądu
    QGraphicsRectItem::hoverEnterEvent(event);
}

void Button::hoverLeaveEvent(QGraphicsSceneHoverEvent *event)
{

    // QBrush brush;
    // brush.setStyle(Qt::SolidPattern);
    // brush.setColor(Qt::darkCyan);
    // setBrush(brush);
    isHovered = false; // Kursor opuścił przycisk
    update();          // Wymuszenie odświeżenia wyglądu
    QGraphicsRectItem::hoverLeaveEvent(event);

}

void Button::resize(int w, int h)
{
    setRect(x(),y(),w,h);
    int xPos = rect().width()/2 - text->boundingRect().width()/2;
    int yPos = rect().height()/2 - text->boundingRect().height()/2;

    text->setPos(xPos, yPos);
}

#include <QPainter>

void Button::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    QBrush brush(isHovered ? QColor(0, 133, 133) : QColor(2, 153, 153));
    QPen pen(Qt::NoPen);

    painter->setBrush(brush);
    painter->setPen(pen);

    painter->drawRoundedRect(rect(), 10, 10);

    // if (text) {
    //     painter->setPen(Qt::white);
    //     painter->drawText(rect(), Qt::AlignCenter, text->toPlainText());
    // }
}

