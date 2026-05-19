#include "Card.h"
#include <QPixmap>
#include "Game.h"
#include <QRegularExpression>
#include <QMatrix3x3>

extern Game *game;

Card::Card(QString w){

    QPixmap pixmap;


    QString filePath = QString(":/cards/cards/%1").arg(w);
    pixmap = QPixmap(filePath);

    QSize newSize(175, 175);
    QPixmap scaledPixmap = pixmap.scaled(newSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    setPixmap(scaledPixmap);

    setTransformOriginPoint(scaledPixmap.width() / 2, scaledPixmap.height() / 2);

    value = w;

    // if (w.contains("ace", Qt::CaseInsensitive)) {
    //     value = 11; // As ma wartość 11 (lub 1 w zależności od reguł gry)
    // } else if (w.contains("king", Qt::CaseInsensitive) ||
    //            w.contains("queen", Qt::CaseInsensitive) ||
    //            w.contains("jack", Qt::CaseInsensitive)) {
    //     value = 10; // Figury mają wartość 10
    // } else {
    //     // Wyciągnięcie wartości liczbowej z nazwy pliku (np. "2Club.png")
    //     QRegularExpression regExp("(\\d+)");  // Using QRegularExpression instead of QRegExp
    //     QRegularExpressionMatch match = regExp.match(w);
    //     if (match.hasMatch()) {
    //         value = match.captured(1).toInt(); // Ustaw wartość liczbową
    //     } else {
    //         value = 0; // Wartość domyślna na wypadek nieprawidłowej nazwy pliku
    //     }
    // }

}

void Card::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    qDebug() << value;
}
