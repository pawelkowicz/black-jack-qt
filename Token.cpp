#include "Token.h"
#include <QPixmap>
#include "Game.h"


extern Game *game;

Token::Token(int w) : value(w) {

    QPixmap pixmap;

    switch (w) {
    case 1:
        pixmap = QPixmap(":/tokens/1.png");
        break;
    case 5:
        pixmap = QPixmap(":/tokens/5.png");
        break;
    case 10:
        pixmap = QPixmap(":/tokens/10.png");
        break;
    case 25:
        pixmap = QPixmap(":/tokens/25.png");
        break;
    case 100:
        pixmap = QPixmap(":/tokens/100.png");
        break;
    case 500:
        pixmap = QPixmap(":/tokens/500.png");
        break;
    default:
        pixmap = QPixmap(); // pusty obrazek na wypadek błędu
        break;
    }

    QSize newSize(100, 100);
    QPixmap scaledPixmap = pixmap.scaled(newSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);


    setPixmap(scaledPixmap);

    setTransformOriginPoint(scaledPixmap.width() / 2, scaledPixmap.height() / 2);

    isMovedFromDeck = false;
}

void Token::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    qDebug() << "Token clicked! Value:" << value << isMovedFromDeck;
    if(isMovedFromDeck==false){
        if(game->money->getMoney()>=value){
            game->money->removeMoney(value);
            game->bet->addBet(value);
            game->addToken(value);
            auto sceneItems = game->scene->items();

            if (game->money->getMoney() < 500 && sceneItems.contains(game->fivehundret)) {
                game->scene->removeItem(game->fivehundret);
            }
            if (game->money->getMoney() < 100 && sceneItems.contains(game->hundret)) {
                game->scene->removeItem(game->hundret);
            }
            if (game->money->getMoney() < 25 && sceneItems.contains(game->twntyfive)) {
                game->scene->removeItem(game->twntyfive);
            }
            if (game->money->getMoney() < 10 && sceneItems.contains(game->ten)) {
                game->scene->removeItem(game->ten);
            }
            if (game->money->getMoney() < 5 && sceneItems.contains(game->five)) {
                game->scene->removeItem(game->five);
            }
            if (game->money->getMoney() < 1 && sceneItems.contains(game->one)) {
                game->scene->removeItem(game->one);
            }
            game->toggleBetBtn();
        }
    }else{
        game->removeLastToken();

        auto sceneItems = game->scene->items();

        if (game->money->getMoney() >= 500 && game->fivehundret && !sceneItems.contains(game->fivehundret)) {
            game->scene->addItem(game->fivehundret);
        }
        if (game->money->getMoney() >= 100 && game->hundret && !sceneItems.contains(game->hundret)) {
            game->scene->addItem(game->hundret);
        }
        if (game->money->getMoney() >= 25 && game->twntyfive && !sceneItems.contains(game->twntyfive)) {
            game->scene->addItem(game->twntyfive);
        }
        if (game->money->getMoney() >= 10 && game->ten && !sceneItems.contains(game->ten)) {
            game->scene->addItem(game->ten);
        }
        if (game->money->getMoney() >= 5 && game->five && !sceneItems.contains(game->five)) {
            game->scene->addItem(game->five);
        }
        if (game->money->getMoney() >= 1 && game->one && !sceneItems.contains(game->one)) {
            game->scene->addItem(game->one);
        }
        game->toggleBetBtn();

    }
}

