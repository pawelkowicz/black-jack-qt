#include "Game.h"
#include "qtimer.h"
#include <QPropertyAnimation>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <random>
#include <QGraphicsItemAnimation>
#include <QTimeLine>


Game::Game(QWidget *parent)
{


    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    setFixedSize(800, 768);

    scene = new QGraphicsScene();
    scene->setSceneRect(0,0,800,768);
    setScene(scene);

    setFrameStyle(QFrame::NoFrame);

    music = new QMediaPlayer();
    QAudioOutput *audioOutput2 = new QAudioOutput();

    music->setAudioOutput(audioOutput2);

    audioOutput2->setVolume(0.2);
    music->setSource(QUrl("qrc:/sounds/bgmusic.mp3"));

    music->play();

    chipSound = new QMediaPlayer();
    chipAudioOutput = new QAudioOutput();

    chipSound->setAudioOutput(chipAudioOutput);

    chipAudioOutput->setVolume(0.2);
    chipSound->setSource(QUrl("qrc:/sounds/ChipSound2.mp3"));


    cardDealSound = new QMediaPlayer();
    cardDealAudioOutput = new QAudioOutput();

    cardDealSound->setAudioOutput(cardDealAudioOutput);

    cardDealAudioOutput->setVolume(0.2);
    cardDealSound->setSource(QUrl("qrc:/sounds/DealingCard.mp3"));


}

void Game::displayMainMenu()
{
    drawPanel(0, 0, 1000, scene->height(), "#2f4f4f", 1, 0);



    Card *ace = new Card("aceDiamond.png");

    ace->setPos(width()/2-ace->boundingRect().width()/2-87.5+40, 75);
    scene->addItem(ace);
    ace->setRotation(-10);

    Card *king = new Card("kingHeart.png");

    king->setPos(width()/2+ace->boundingRect().width()/2-87.5-40, 75);
    scene->addItem(king);
    king->setRotation(10);


    drawPanel(0, 0, 1000, scene->height(), "#000000", 0.2, 0);

    QGraphicsTextItem *pBet = new QGraphicsTextItem("BLACK JACK");
    scene->addItem(pBet);

    pBet->setDefaultTextColor(Qt::white);
    pBet->setFont(QFont("times", 40));

    pBet->setPos(width()/2-pBet->boundingRect().width()/2, 225);

    Button *play = new Button("Play");

    play->setPos(width()/2 - play->boundingRect().width()/2, 400);

    connect(play, SIGNAL(clicked()),this , SLOT(rateScreen()));

    scene->addItem(play);

    Button *quit = new Button("Quit");

    quit->setPos(width()/2 - quit->boundingRect().width()/2, 400+play->boundingRect().height()+20);

    connect(quit, SIGNAL(clicked()),this , SLOT(close()));

    scene->addItem(quit);

    volume = new Volume();
    scene->addItem(volume);

    if(isMuted) volume->setMute();

    info = new Info;

    scene->addItem(info);


}

void Game::rateScreen()
{
    scene->clear();

    drawPanel(0, 0, 1000, scene->height()-150, "#2f4f4f", 1, 0); //kolor tla
    drawPanel(0, scene->height()-150, 1000, 150, "#312d2d", 1, 0); //kolor dolnego panelu
    //drawPanel(0, 0, 1000, scene->height()-150, "#00B8B8", 1); //kolor tla
    //drawPanel(0, scene->height()-150, 1000, 150, "#8B4513", 1); //kolor dolnego panelu

    money = new Money();

    qDebug() << moneySave;

    if(moneySave == 0) moneySave = 50;

    money->setMoney(moneySave);

    scene->addItem(money);

    money->setPos(width()/2-money->boundingRect().width()/2,80);

    ///////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////// Inicjalizacja tokenow na dole ////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////

    one = new Token(1);
    five = new Token(5);
    ten = new Token(10);
    twntyfive = new Token(25);
    hundret = new Token(100);
    fivehundret = new Token(500);

    QPointF oneFinalPos(37.5, scene->height() - 75 - 50);
    QPointF fiveFinalPos(oneFinalPos.x() + 125, scene->height() - 75 - 50);
    QPointF tenFinalPos(fiveFinalPos.x() + 125, scene->height() - 75 - 50);
    QPointF twntyfiveFinalPos(tenFinalPos.x() + 125, scene->height() - 75 - 50);
    QPointF hundretFinalPos(twntyfiveFinalPos.x() + 125, scene->height() - 75 - 50);
    QPointF fivehundretFinalPos(hundretFinalPos.x() + 125, scene->height() - 75 - 50);

    one->setPos(oneFinalPos.x()+50, height()+100);
    five->setPos(oneFinalPos.x()+50, height()+100);
    ten->setPos(oneFinalPos.x()+50, height()+100);
    twntyfive->setPos(oneFinalPos.x()+50, height()+100);
    hundret->setPos(oneFinalPos.x()+50, height()+100);
    fivehundret->setPos(oneFinalPos.x()+50, height()+100);

    if (money->getMoney() >= 1) {
        scene->addItem(one);
    }

    if (money->getMoney() >= 5) {
        scene->addItem(five);
    }

    if (money->getMoney() >= 10) {
        scene->addItem(ten);
    }

    if (money->getMoney() >= 25) {
        scene->addItem(twntyfive);
    }

    if (money->getMoney() >= 100) {
        scene->addItem(hundret);
    }

    if (money->getMoney() >= 500) {
        scene->addItem(fivehundret);
    }



    animateTokenEntry(one, oneFinalPos, 0);
    animateTokenEntry(five, fiveFinalPos, 100);
    animateTokenEntry(ten, tenFinalPos, 200);
    animateTokenEntry(twntyfive, twntyfiveFinalPos, 300);
    animateTokenEntry(hundret, hundretFinalPos, 400);
    animateTokenEntry(fivehundret, fivehundretFinalPos, 500);

    ///////////////////////////////////////////////////////////////////////////////////////////
    /////////////////// Inicjalizacja napisu money i bet i place bet i bet btn///////////////
    /////////////////////////////////////////////////////////////////////////////////////////

    QGraphicsTextItem *pBet = new QGraphicsTextItem("Place a bet");



    scene->addItem(pBet);

    pBet->setDefaultTextColor(Qt::white);
    pBet->setFont(QFont("times", 30));

    pBet->setPos(width()/2-pBet->boundingRect().width()/2, 25);



    bet = new Bet();

    //scene->addItem(bet);

    //bet->setPos(0, money->pos().y()+money->boundingRect().height()+10);
    //bet->setPos(width()/2 - bet->boundingRect().width()/2, (scene->height() - 100) / 2);

    betBtn = new Button("Play");

    betBtn->setPos(width()/2 - betBtn->boundingRect().width()/2, 500);

    connect(betBtn, SIGNAL(clicked()),this , SLOT(start()));

    ///////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////// Ustawianie muzyki ////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////


    volume = new Volume();
    scene->addItem(volume);

    if(isMuted) volume->setMute();

    quitBtn = new Quit();

    scene->addItem(quitBtn);


}

void Game::updateVisibleTokens()
{
    auto sceneItems = scene->items();
    for (auto token : tokenSet) {
        if(sceneItems.contains(token)) scene->removeItem(token);
    }

    int visibleCount = std::min(maxVisibleTokens, static_cast<int>(tokenSet.size()));

    int startX = (scene->width() - 500) / 2;
    int startY = (scene->height() - 100) / 2 - 100;

    int pos = 0;
    for (int i = tokenSet.size() - visibleCount; i < tokenSet.size(); ++i) {
        Token* token = tokenSet[i];

        token->setPos(startX + pos * tokenSpacing, startY);
        offsetTokens = startX+pos*tokenSpacing + tokenSpacing;
        ++pos;

        scene->addItem(token);
    }
}




void Game::addToken(int value)
{
    chipSound->stop();
    chipSound->setPosition(0);
    chipSound->play();

    numberOfTokens++;

    QPointF initialPos;

    switch (value) {
    case 1:
        initialPos = QPointF(37.5, scene->height() - 75 - 50);
        break;
    case 5:
        initialPos = QPointF(37.5 + 125, scene->height() - 75 - 50);
        break;
    case 10:
        initialPos = QPointF(37.5 + 250, scene->height() - 75 - 50);
        break;
    case 25:
        initialPos = QPointF(37.5 + 375, scene->height() - 75 - 50);
        break;
    case 100:
        initialPos = QPointF(37.5 + 500, scene->height() - 75 - 50);
        break;
    case 500:
        initialPos = QPointF(37.5 + 625, scene->height() - 75 - 50);
        break;
    default:
        initialPos = QPointF(0, 0);
        break;
    }

    Token* token = new Token(value);
    token->isMovedFromDeck = true;
    scene->addItem(token);
    token->setPos(initialPos);

    QPropertyAnimation* animation = new QPropertyAnimation(token, "pos");
    animation->setDuration(500);
    animation->setStartValue(initialPos);

    if(offsetTokens == 0){
        offsetTokens = (scene->width() - 500) / 2;
    }

    if(offsetTokens == (scene->width() - 500) / 2 + maxVisibleTokens * tokenSpacing){
        offsetTokens-=tokenSpacing;                                                       // nakladanie na poprzedni
    }



    animation->setEndValue(QPointF(offsetTokens, (scene->height() - 100) / 2 - 100));
    animation->setEasingCurve(QEasingCurve::OutBack);
    animation->start();

    offsetTokens+=15; // aby po kliknieciu 2 na raz lecialy w inne pozycje - potem i tak sie zmienia

    connect(animation, &QPropertyAnimation::finished, token, [this]() {
        updateVisibleTokens();
    });

    tokenSet.push_back(token);
}



void Game::removeLastToken()
{
    chipSound->stop();
    chipSound->setPosition(0);
    chipSound->play();

    numberOfTokens--;

    if (tokenSet.empty()) return;

    Token* token = tokenSet.last();
    tokenSet.pop_back();

    QPointF initialPos;


    switch (token->value) {
    case 1:
        initialPos = QPointF(37.5, scene->height() - 75 - 50);
        break;
    case 5:
        initialPos = QPointF(37.5 + 125, scene->height() - 75 - 50);
        break;
    case 10:
        initialPos = QPointF(37.5 + 250, scene->height() - 75 - 50);
        break;
    case 25:
        initialPos = QPointF(37.5 + 375, scene->height() - 75 - 50);
        break;
    case 100:
        initialPos = QPointF(37.5 + 500, scene->height() - 75 - 50);
        break;
    case 500:
        initialPos = QPointF(37.5 + 625, scene->height() - 75 - 50);
        break;
    default:
        initialPos = QPointF(0, 0);
        break;
    }

    token->isMovedFromDeck = false;


    money->addMoney(token->value);


    QPropertyAnimation* animation = new QPropertyAnimation(token, "pos");
    animation->setDuration(500);
    animation->setStartValue(QPointF(token->pos()));
    animation->setEndValue(QPointF(initialPos));
    animation->setEasingCurve(QEasingCurve::OutBack);

    token->setZValue(1);


    connect(animation, &QPropertyAnimation::finished, token, [token, animation, this]() {
        scene->removeItem(token);
        token->deleteLater();
        animation->deleteLater();
    });

    animation->start();


    bet->removeBet(token->value);


    updateVisibleTokens();

    if(numberOfTokens==0) offsetTokens = 0;
}

void Game::toggleBetBtn()
{
    if(numberOfTokens > 0 && !scene->items().contains(betBtn)){
        scene->addItem(betBtn);
        scene->addItem(bet);
    } else if (numberOfTokens == 0){
        scene->removeItem(betBtn);
        scene->removeItem(bet);
    }
    bet->setPos(width()/2 - bet->boundingRect().width()/2, (scene->height() - 100) / 2 + 50);
}

void Game::animateTokenEntry(Token *token, QPointF finalPos, int delay)
{
    QTimer::singleShot(delay, [token, finalPos, this]() {
        QPropertyAnimation* animation = new QPropertyAnimation(token, "pos");
        animation->setDuration(250);
        animation->setStartValue(QPointF(finalPos.x()+50, height() + 100));
        animation->setEndValue(finalPos);
        animation->setEasingCurve(QEasingCurve::OutBack);
        animation->start(QAbstractAnimation::DeleteWhenStopped);
    });
}

void Game::updateAmounts()
{
    playerAmount->setPlayerAmount(calculateHandValue(cPlayer));

    croupierAmount->setCroupierAmount(calculateHandValue(cCroupier), standClicked);

    if(isSplitClicked){
        playerAmount->setPlayerAmount(calculateHandValue(cPlayerSplitted2));
        playerAmount2->setPlayerAmount(calculateHandValue(cPlayerSplitted1));


    }
    // qDebug() << playerAmount;
    // qDebug() << croupierAmount;
}

#include <QRegularExpression>

int Game::calculateHandValue(QVector <Card *> hand)
{
    int total = 0;
    int num_aces = 0;

    for(int i = 0; i < hand.size(); i++){
        QString w = hand[i]->value;
        if (w.contains("ace", Qt::CaseInsensitive)) {
            total += 11;
            num_aces+=1;
        } else if (w.contains("king", Qt::CaseInsensitive) ||
                   w.contains("queen", Qt::CaseInsensitive) ||
                   w.contains("jack", Qt::CaseInsensitive)) {
            total += 10;
        } else {

            QRegularExpression regExp("(\\d+)");
            QRegularExpressionMatch match = regExp.match(w);
            if (match.hasMatch()) {
                total += match.captured(1).toInt();
            } else {
                //qDebug() << "Nieprawidłowa nazwa karty:" << w;
                continue;
            }
        }

        while (total > 21 && num_aces > 0){
            total-=10;
            num_aces-=1;
        }
    }

    return total;
}

QString Game::drawCard(QVector<QString> &cardFileNames)
{
    if (cardFileNames.empty()) {
        throw std::runtime_error("Wektor kart jest pusty, nie można wylosować karty.");
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, cardFileNames.size() - 1);

    int index = dis(gen);
    QString card = cardFileNames[index];

    cardFileNames.erase(cardFileNames.begin() + index);

    return card;
}

void Game::initializeCards()
{
    int wCards = 175+(playerCards.size()-1)*55;
    int offset = width()/2 - wCards/2; // 175 - width card; wazne aby bylo na srodku
    for(int i = 0; i < playerCards.size(); i++){
        Card *card = new Card(playerCards[i]);

        //card->setPos(offset, 350);
        scene->addItem(card);

        QPropertyAnimation* animation = new QPropertyAnimation(card, "pos");
        animation->setDuration(250);
        animation->setStartValue(QPointF(20, -200));
        animation->setEndValue(QPointF(offset, 350));
        animation->setEasingCurve(QEasingCurve::InOutQuad);

        // QPointF finalPosition(offset, 350);
        // QObject::connect(animation, &QPropertyAnimation::finished, [card, finalPosition]() {
        //     card->setPos(finalPosition); // Zapisanie końcowej pozycji
        //     qDebug() << "Po zakończeniu animacji: " << card->x();
        // });
        cPlayer.push_back(card);

        offset+=card->boundingRect().width()-120;
        animation->start();

        cardDealSound->play();
        //qDebug() << card->x();
    }


    offset = width()/2 - wCards/2;
    for(int i = 0; i < croupierCards.size(); i++){
        Card *card = new Card(croupierCards[i]);
        cCroupier.push_back(card);
        if(i==0) continue;



        //card->setPos(offset2, 350);
        scene->addItem(card);

        QPropertyAnimation* animation = new QPropertyAnimation(card, "pos");
        animation->setDuration(250);
        animation->setStartValue(QPointF(20, -200));
        animation->setEndValue(QPointF(offset, 50));
        animation->setEasingCurve(QEasingCurve::InOutQuad);


        offset+=card->boundingRect().width()-120;
        animation->start();

        cardDealSound->play();

        if (i == 2) {
            connect(animation, &QPropertyAnimation::finished, this, [this]() {
                if (calculateHandValue(cCroupier) == 21 && calculateHandValue(cPlayer) == 21) {
                    showAllCroupierCards();
                    gameOver("Draw");
                    standClicked = true;
                    updateAmounts();

                    return;
                }

                if (calculateHandValue(cCroupier) == 21 && ((croupierCards[1] != "aceClub.png" && croupierCards[1] != "aceDiamond.png" && croupierCards[1] != "aceHeart.png" && croupierCards[1] != "aceSpade.png")
                    || moneySave < betb/2)) {
                    showAllCroupierCards();
                    gameOver("Lose");
                    standClicked = true;
                    updateAmounts();
                    return;
                }

                if (calculateHandValue(cPlayer) == 21) {
                    showAllCroupierCards();
                    gameOver("Win");
                    standClicked = true;
                    updateAmounts();
                    return;
                }

                initializeButtons();
            });
        }
    }


}



void Game::addCroupierCard()
{
    QString newCard = drawCard(cardsToPlay);
    //qDebug() << newCard;

    // qDebug() << croupierCards.size();
    // qDebug() << cCroupier.size();


    for(int i = 0; i < croupierCards.size(); i++){
        Card *card = cCroupier[i];

        if(i==2) continue;

        //card->setPos(offset, 50);

        QPropertyAnimation* animation = new QPropertyAnimation(card, "pos");
        animation->setDuration(250);
        animation->setStartValue(QPointF(cCroupier[i]->x(), 50));
        animation->setEndValue(QPointF(cCroupier[i]->x()-55/2, 50));
        animation->setEasingCurve(QEasingCurve::InOutQuad);

        // QPointF finalPosition(cCroupier[i]->x()-55/2, 50);
        // QObject::connect(animation, &QPropertyAnimation::finished, [card, finalPosition]() {
        //     card->setPos(finalPosition);
        //     qDebug() << "Po zakończeniu animacji: " << card->x();
        // });

        animation->start();
    }

    croupierCards.push_back(newCard);

    Card *cardToAdd = new Card(newCard);

    int x = cCroupier.last()->x()+27.5;
    //qDebug() << cCroupier.last()->x();

    scene->addItem(cardToAdd);

    QPropertyAnimation* animation = new QPropertyAnimation(cardToAdd, "pos");
    animation->setDuration(250);
    animation->setStartValue(QPointF(20, -200));
    animation->setEndValue(QPointF(x, 50));
    animation->setEasingCurve(QEasingCurve::InOutQuad);


    animation->start();

    //cardToAdd->setPos(x, 50);

    cCroupier.push_back(cardToAdd);

    cardDealSound->play();
}


void Game::checkWin()
{
    if (!isSplitClicked) {
        if (croupierAmount->getCroupierAmount() > 21 && standClicked) {
            gameOver("Win");
        } else if (playerAmount->getPlayerAmount() > 21) {
            gameOver("Lose");
        } else if (playerAmount->getPlayerAmount() == 21) {
            if(croupierAmount->getCroupierAmount() == 21){
                int croupierAdded = cCroupier.size()-3;
                int playerAdded = cPlayer.size()-2;

                if(croupierAdded < playerAdded){
                    gameOver("Lose");
                } else if(playerAdded < croupierAdded){
                    gameOver("Win");
                } else{
                    gameOver("Draw");
                }
            } else {
                gameOver("Win");
                //bet->addBet(betb);
            }
        } else if (playerAmount->getPlayerAmount() < 21 && standClicked) {
            if (playerAmount->getPlayerAmount() > croupierAmount->getCroupierAmount()) {
                gameOver("Win");
                //bet->addBet(betb);
            } else if (playerAmount->getPlayerAmount() < croupierAmount->getCroupierAmount()) {
                gameOver("Lose");
                //bet->removeBet(betb);
            } else {
                gameOver("Draw");
            }
        }
    } else {
        if(actualHand == "splitted1"){
            if(playerAmount2->getPlayerAmount() > 21){
                qDebug() << "reka 1 przegrana";
                firstResult = "Lose";
                s1Check = true;
                isGameOver = true;
                hitCoolDown = true;
                QTimer::singleShot(500, this, &Game::standF);

            }
            if(playerAmount2->getPlayerAmount() == 21){
                //qDebug() << "reka 1 wygrana"; // podane dalej do sprawdzenia bo krupier moze mieoc 21
                s1Check = true;
                isGameOver = true;
                hitCoolDown = true;
                QTimer::singleShot(500, this, &Game::standF);

            }

        } else if(actualHand == "splitted2"){
            if(playerAmount->getPlayerAmount() > 21){
                qDebug() << "reka 2 przegrana";
                secondResult = "Lose";
                s2Check = true;
                QTimer::singleShot(500, this, &Game::standF);

            }
            if(playerAmount->getPlayerAmount() == 21){
                //qDebug() << "reka 2 wygrana";
                s2Check = true;
                QTimer::singleShot(500, this, &Game::standF);

            }

        }
    }
}

void Game::initializeButtons()
{
    hit = new Button("HIT");
    stand = new Button("STAND");
    doubleDown = new Button("DOUBLE");

    hit->resize(170, 50);
    stand->resize(170, 50);
    doubleDown->resize(170, 50);

    QPointF hitFinalPos(30, height() - 75 - hit->boundingRect().height() / 2);
    QPointF standFinalPos(30 + hit->boundingRect().width() + 20, height() - 75 - stand->boundingRect().height() / 2);
    QPointF doubleDownFinalPos(standFinalPos.x() + stand->boundingRect().width() + 20, standFinalPos.y());
    QPointF splitFinalPos(doubleDownFinalPos.x() + doubleDown->boundingRect().width() + 20, standFinalPos.y());

    hit->setPos(width() / 2, -100);
    stand->setPos(width() / 2, -100);
    if(moneySave >= betb) doubleDown->setPos(width() / 2, -100);

    animateButtonEntry(hit, hitFinalPos, 0);
    animateButtonEntry(stand, standFinalPos, 50);
    animateButtonEntry(doubleDown, doubleDownFinalPos, 100);

    scene->addItem(hit);
    scene->addItem(stand);
    if(moneySave >= betb) scene->addItem(doubleDown);

    connect(hit, SIGNAL(clicked()),this , SLOT(hitFBtn()));
    connect(stand, SIGNAL(clicked()),this , SLOT(standF()));
    connect(doubleDown, SIGNAL(clicked()),this , SLOT(doubleDownF()));

    if(isSplit() && (moneySave >= betb)){
        split = new Button("SPLIT");

        split->resize(170,50);
        split->setPos(width() / 2, -100);

        animateButtonEntry(split, splitFinalPos, 150);
        connect(split, SIGNAL(clicked()),this , SLOT(splitF()));

        scene->addItem(split);



    }
}

void Game::animateButtonEntry(Button *button, QPointF finalPos, int delay)
{
    QTimer::singleShot(delay, [button, finalPos, this]() {
        QPropertyAnimation* animation = new QPropertyAnimation(button, "pos");
        animation->setDuration(250);
        animation->setStartValue(QPointF(finalPos.x()+50, height()+100));
        animation->setEndValue(finalPos);
        animation->setEasingCurve(QEasingCurve::OutBack);
        animation->start(QAbstractAnimation::DeleteWhenStopped);
    });
}










void Game::hitF(QVector<Card*>& cX, QVector<QString>& xCards)
{
    auto sceneItems = scene->items(); // Pobranie wszystkich elementów sceny

    if (sceneItems.contains(doubleDown)) {
        scene->removeItem(doubleDown);
    }
    if (sceneItems.contains(split)) {
        scene->removeItem(split);
    }
    if (sceneItems.contains(insurance)) {
        scene->removeItem(insurance);
    }

    //qDebug() << hitCoolDown;

    if(hitCoolDown == false){
        hitCoolDown = true;
        QString newCard = drawCard(cardsToPlay);
        // qDebug() << newCard;

        for(int i = 0; i < xCards.size(); i++){
            Card *card = cX[i];

            QPropertyAnimation* animation = new QPropertyAnimation(card, "pos");
            animation->setDuration(250);
            animation->setStartValue(QPointF(cX[i]->x(), 350));
            animation->setEndValue(QPointF(cX[i]->x()-55/2, 350));
            animation->setEasingCurve(QEasingCurve::InOutQuad);
            animation->start();
        }

        xCards.push_back(newCard);

        Card *cardToAdd = new Card(newCard);

        int x = cX.last()->x() + 27.5;
        //qDebug() << cX.last()->x();

        scene->addItem(cardToAdd);

        QPropertyAnimation* animation = new QPropertyAnimation(cardToAdd, "pos");
        animation->setDuration(250);
        animation->setStartValue(QPointF(20, -200));
        animation->setEndValue(QPointF(x, 350));
        animation->setEasingCurve(QEasingCurve::InOutQuad);

        connect(animation, &QPropertyAnimation::finished, [this]() {
            if(!isGameOver) hitCoolDown = false;
        });

        animation->start();
        cardDealSound->play();

        cX.push_back(cardToAdd);

        updateAmounts();
        if(playerAmount->getPlayerAmount()==21 && actualHand == "player"){
            hitCoolDown= true;
            QTimer::singleShot(500, this, &Game::standF);
            return;
        }


        checkWin();
    }
}

void Game::hitFBtn()
{
    if(actualHand=="player") hitF(cPlayer, playerCards);
    else if (actualHand == "splitted1") hitF(cPlayerSplitted1, playerCardsSplitted1);
    else if (actualHand == "splitted2"){
        //hitCoolDown = false;

        hitF(cPlayerSplitted2, playerCardsSplitted2);

    }
    else{
        qDebug() << "błond krytyczny";
    }
}

#include "QTimer"

void Game::processCroupierTurn(bool g)
{
    isGameOver = true;
    if (croupierAmount->getCroupierAmount() < 17) {
        QTimer::singleShot(500, this, [this]() {
            addCroupierCard();
            updateAmounts();
            processCroupierTurn(false); // Rekurencyjne wywołanie dla następnej iteracji
        });
    } else{


        if(actualHand == "splitted2"){
            if(croupierAmount->getCroupierAmount() > 21){
                if(!s1Check){
                    qDebug() << "krupierd odwalil maniane reka 1 wygrywa";
                    firstResult = "Win";
                    s1Check = true;
                }
                if(!s2Check){
                    qDebug() << "krupierd odwalil maniane reka 2 wygrywa";
                    secondResult = "Win";
                    s2Check = true;
                }

            }


            if(s1Check == false){ // porownanie z krupierem
                if(playerAmount2->getPlayerAmount() > croupierAmount->getCroupierAmount()){
                    qDebug() << "pierwsza reka wygrana z krupierem";
                    firstResult = "Win";
                } else if(playerAmount2->getPlayerAmount() < croupierAmount->getCroupierAmount()){
                    qDebug() << "pierwsza reka przegrana z krupierem";
                    firstResult = "Lose";
                } else if(playerAmount2->getPlayerAmount() == croupierAmount->getCroupierAmount()){
                    qDebug() << "pierwsza reka remis z krupierem";
                    firstResult = "Draw";
                }
            }

            if(s2Check == false){
                if(playerAmount->getPlayerAmount() > croupierAmount->getCroupierAmount()){
                    qDebug() << "durga reka wygrana z krupierem";
                    secondResult = "Win";
                } else if(playerAmount->getPlayerAmount() < croupierAmount->getCroupierAmount()){
                    qDebug() << "druga reka przegrana z krupierem";
                    secondResult = "Lose";
                } else if(playerAmount->getPlayerAmount() == croupierAmount->getCroupierAmount()){
                    qDebug() << "druga reka remis z krupierem";
                    secondResult = "Draw";
                }
            }

            if(s1Check==true){
                if(playerAmount2->getPlayerAmount() == 21){
                    if (croupierAmount->getCroupierAmount() == 21){
                        int croupierAdded = cCroupier.size() -3;
                        int playerAdded = cPlayerSplitted1.size()-1;

                        if(playerAdded > croupierAdded){
                            qDebug() << "w 1 rece po dogrywce krupier";
                            firstResult = "Lose";
                        } else if(croupierAdded > playerAdded){
                            qDebug() << "w 1 rece po dogrywce gracz";
                            firstResult = "Win";

                        } else {
                            qDebug() << "w 1 rece po dogrywce remis";
                            firstResult = "Draw";
                        }
                    } else{
                        qDebug() << "1 reka wygrana";
                        firstResult = "Win";
                    }
                }
            }
            if(s2Check==true){
                if(playerAmount->getPlayerAmount() == 21){
                    if (croupierAmount->getCroupierAmount() == 21){
                        int croupierAdded = cCroupier.size()-3;
                        int playerAdded = cPlayerSplitted2.size()-1;

                        if(playerAdded > croupierAdded){
                            qDebug() << "w 2 rece po dogrywce krupier";
                            secondResult = "Lose";
                        } else if(croupierAdded > playerAdded){
                            qDebug() << "w 2 rece po dogrywce gracz";
                            secondResult = "Win";

                        } else {
                            qDebug() << "w 2 rece po dogrywce remis";
                            secondResult = "Draw";
                        }
                    } else{
                        qDebug() << "2 reka wygrana";
                        secondResult = "Win";
                    }
                }
            }

            gameOver("");
            return;
        }

        checkWin();
    }
}


#include <QGraphicsScale>
#include <QGraphicsRotation>
#include <QParallelAnimationGroup>
#include <QPropertyAnimation>

void Game::showAllCroupierCards() {
    QPointF point = cCroupier[2]->pos();

    // Skala i rotacja podczas obracania
    QGraphicsRotation* rotationOut = new QGraphicsRotation();
    cCroupier[2]->setTransformations({rotationOut});

    QPropertyAnimation* rotateOut = new QPropertyAnimation(rotationOut, "angle");
    rotateOut->setDuration(100);
    rotateOut->setStartValue(0);
    rotateOut->setEndValue(45);  // Rotacja do połowy obrotu

    connect(rotateOut, &QPropertyAnimation::finished, [=]() {
        scene->removeItem(cCroupier[2]);

        // Dodanie nowej karty
        scene->addItem(cCroupier[0]);
        cCroupier[0]->setPos(point);

        QGraphicsRotation* rotationIn = new QGraphicsRotation();
        cCroupier[0]->setTransformations({rotationIn});

        QPropertyAnimation* rotateIn = new QPropertyAnimation(rotationIn, "angle");
        rotateIn->setDuration(100);
        rotateIn->setStartValue(45);  // Rozpoczynamy od obrotu 90 stopni
        rotateIn->setEndValue(0);    // Kończymy obrót

        rotateIn->start(QAbstractAnimation::DeleteWhenStopped);
    });

    rotateOut->start(QAbstractAnimation::DeleteWhenStopped);
}

QString Game::checkValue(QString card)
{
    QString value;

    if (card.contains("ace", Qt::CaseInsensitive)) {
        value = "ace";
    } else if (card.contains("king", Qt::CaseInsensitive)) {
        value = "king";
    } else if  (card.contains("queen", Qt::CaseInsensitive)){
        value = "queen";
    } else if  (card.contains("jack", Qt::CaseInsensitive)){
        value = "jack";
    } else {

        QRegularExpression regExp("(\\d+)");
        QRegularExpressionMatch match = regExp.match(card);
        if (match.hasMatch()) {
            value = match.captured(1); // Ustacard cardartość liczbocardą
        } else {
            qDebug() << "Niepracardidłocarda nazcarda karty:" << card;

        }
    }

    return value;
}

bool Game::isSplit()
{
    QString card1 = playerCards[0];
    QString card2 = playerCards[1];

    if(checkValue(card1) == checkValue(card2)){
        return true;
    }


    return false;
}

void Game::gameOver(QString result)
{
    hitCoolDown = true;
    isGameOver = true;
    // Tworzenie timera


    QTimer::singleShot(1000, [=]() {
        if(isSplitClicked){


            if(firstResult == "Win") moneySave += 2*betb;
            else if (firstResult == "Draw") moneySave += betb;
            else if (firstResult == "Lose") moneySave += 0;

            if(secondResult == "Win") moneySave += 2*betb;
            else if (secondResult == "Draw") moneySave += betb;
            else if (secondResult == "Lose") moneySave += 0;

            int w = 400;
            int h = 370;

            drawPanel(0, 0, width(), height(), QColor(QString("#272727")), 0.3, 0);

            drawPanel(width()/2-w/2, height()/2-h/2, w, h, QColor(QString("#ffffff")), 1, 10);

            QGraphicsTextItem *gameOver = new QGraphicsTextItem("Game Over");

            gameOver->setDefaultTextColor(Qt::black);
            gameOver->setFont(QFont("times", 30));

            gameOver->setPos(width()/2-gameOver->boundingRect().width()/2, height()/2-h/2 + 40);

            scene->addItem(gameOver);

            QGraphicsTextItem *hand1 = new QGraphicsTextItem("Hand 1: "+firstResult);

            hand1->setDefaultTextColor(Qt::black);
            hand1->setFont(QFont("times", 15));

            hand1->setPos(width()/2-hand1->boundingRect().width()/2, height()/2-h/2 + 100);

            scene->addItem(hand1);

            QGraphicsTextItem *hand2 = new QGraphicsTextItem("Hand 2: "+ secondResult);

            hand2->setDefaultTextColor(Qt::black);
            hand2->setFont(QFont("times", 15));

            hand2->setPos(width()/2-hand2->boundingRect().width()/2, height()/2-h/2 + 120);

            scene->addItem(hand2);

            Button *playAgain = new Button("Play Again");

            connect(playAgain, SIGNAL(clicked()),this , SLOT(playAgain()));

            playAgain->setPos(width()/2-playAgain->boundingRect().width()/2, height()/2-h/2 + 200);

            scene->addItem(playAgain);

            Button *quit = new Button("Quit");

            connect(quit, SIGNAL(clicked()),this , SLOT(close()));

            quit->setPos(width()/2-quit->boundingRect().width()/2, height()/2-h/2 + 260);

            scene->addItem(quit);


            money->setMoney(moneySave);
            return;
        }

        if(result == "Win") moneySave += 2*betb;
        else if (result == "Draw") moneySave += betb;
        else if (result == "Lose") moneySave += 0;

        qDebug() << moneySave;


        int w = 400;
        int h = 370;

        drawPanel(0, 0, width(), height(), QColor(QString("#272727")), 0.3, 0);

        drawPanel(width()/2-w/2, height()/2-h/2, w, h, QColor(QString("#ffffff")), 1, 10);

        QGraphicsTextItem *gameOver = new QGraphicsTextItem(result);

        gameOver->setDefaultTextColor(Qt::black);
        gameOver->setFont(QFont("times", 30));

        gameOver->setPos(width()/2-gameOver->boundingRect().width()/2, height()/2-h/2 + 40);

        scene->addItem(gameOver);

        Button *playAgain = new Button("Play Again");

        connect(playAgain, SIGNAL(clicked()),this , SLOT(playAgain()));

        playAgain->setPos(width()/2-playAgain->boundingRect().width()/2, height()/2-h/2 + 200);

        scene->addItem(playAgain);

        Button *quit = new Button("Quit");

        connect(quit, SIGNAL(clicked()),this , SLOT(close()));

        quit->setPos(width()/2-quit->boundingRect().width()/2, height()/2-h/2 + 260);

        scene->addItem(quit);

        money->setMoney(moneySave);
    });
}

void Game::resetGame()
{
    tokenSet.clear();

    offsetTokens = 0;
    numberOfTokens = 0;

    standClicked = false;

    s1Check = false;
    s2Check = false;

    isGameOver = false;

    hitCoolDown = false;

    firstResult = "none";
    secondResult = "none";

    cardsToPlay.clear();

    playerCards.clear();
    croupierCards.clear();

    playerCardsSplitted1.clear();
    playerCardsSplitted2.clear();

    cPlayer.clear();
    cCroupier.clear();

    cPlayerSplitted1.clear();
    cPlayerSplitted2.clear();

    isSplitClicked = false;
    insuranceBet = 0;

    scene->clear();


    displayMainMenu();
}





void Game::standF()
{
    auto sceneItems = scene->items(); // Pobranie wszystkich elementów sceny

    if (sceneItems.contains(doubleDown)) {
        scene->removeItem(doubleDown);
    }
    if (sceneItems.contains(split)) {
        scene->removeItem(split);
    }
    if (sceneItems.contains(insurance)) {
        scene->removeItem(insurance);
    }


    if(actualHand == "splitted1"){
        isGameOver = false;
        hitCoolDown = false;
    }

    if(isGameOver){
        return;
    }


    if(actualHand == "splitted1"){
        actualHand = "splitted2";
        hitFBtn();


        return;
    }

    if(actualHand == "splitted2"){
        standClicked = true;
        updateAmounts();
        showAllCroupierCards();
        processCroupierTurn(true);



        return;
    }

    if(actualHand == "player"){


        standClicked = true;
        updateAmounts();
        //addCroupierCard();
        showAllCroupierCards();
        if(playerAmount->getPlayerAmount() > 21) {

            return;
        }
        processCroupierTurn(true);
    }

    //checkWin();
}

void Game::doubleDownF()
{

    auto sceneItems = scene->items(); // Pobranie wszystkich elementów sceny

    if (sceneItems.contains(doubleDown)) {
        scene->removeItem(doubleDown);
    }
    if (sceneItems.contains(split)) {
        scene->removeItem(split);
    }
    if (sceneItems.contains(insurance)) {
        scene->removeItem(insurance);
    }
    bet->addBet(bet->getBet());
    moneySave -= betb;
    betb += betb;
    money->setMoney(moneySave);

    hitF(cPlayer, playerCards);

    QTimer::singleShot(500, this, &Game::standF);

}

void Game::splitF()
{
    auto sceneItems = scene->items(); // Pobranie wszystkich elementów sceny

    if (sceneItems.contains(doubleDown)) {
        scene->removeItem(doubleDown);
    }
    if (sceneItems.contains(split)) {
        scene->removeItem(split);
    }
    if (sceneItems.contains(insurance)) {
        scene->removeItem(insurance);
    }

    moneySave -= betb;
    money->setMoney(moneySave);
    isSplitClicked = true;
    actualHand = "splitted1";

    QPropertyAnimation *animation1 = new QPropertyAnimation(cPlayer[0], "pos");
    animation1->setDuration(250);
    animation1->setStartValue(cPlayer[0]->pos());
    animation1->setEndValue(QPointF(100, cPlayer[0]->y()));

    connect(animation1, &QPropertyAnimation::finished, this, &Game::hitFBtn);

    animation1->start(QAbstractAnimation::DeleteWhenStopped);


    QPropertyAnimation *animation2 = new QPropertyAnimation(cPlayer[1], "pos");
    animation2->setDuration(250);
    animation2->setStartValue(cPlayer[1]->pos());
    animation2->setEndValue(QPointF(700 - cPlayer[1]->boundingRect().width(), cPlayer[1]->y()));
    animation2->start(QAbstractAnimation::DeleteWhenStopped);

    cPlayerSplitted1.push_back(cPlayer[0]);
    cPlayerSplitted2.push_back(cPlayer[1]);

    playerCardsSplitted1.push_back(playerCards[0]);
    playerCardsSplitted2.push_back(playerCards[1]);

    playerAmount2 = new PlayerAmount();

    playerAmount->setPos(700, 300);

    playerAmount2->setPos(800-700-playerAmount->boundingRect().width(), 300);

    scene->addItem(playerAmount2);

    updateAmounts();

    bet->addBet(bet->getBet());

    //hitFBtn();

}

void Game::insuranceF()
{
    insuranceBet = betb / 2;
    moneySave -= insuranceBet;

    if(moneySave < betb){
        auto sceneItems = scene->items(); // Pobranie wszystkich elementów sceny

        if (sceneItems.contains(doubleDown)) {
            scene->removeItem(doubleDown);
        }
        if (sceneItems.contains(split)) {
            scene->removeItem(split);
        }
    }
    QPropertyAnimation* animation = new QPropertyAnimation(insurance, "pos");
    animation->setDuration(1000); // czas trwania animacji w milisekundach (1 sekunda)
    animation->setStartValue(QPointF(40, 50)); // pozycja startowa (poza ekranem)
    animation->setEndValue(QPointF(-insurance->boundingRect().width(), 50)); // pozycja końcowa (na ekranie)
    animation->setEasingCurve(QEasingCurve::InBounce); // efekt animacji (np. odbicie)
    animation->start(QAbstractAnimation::DeleteWhenStopped); // automatyczne usunięcie animacji po zakończeniu

    //scene->removeItem(insurance);

    money->setMoney(moneySave);

    QGraphicsTextItem *text = new QGraphicsTextItem("The dealer does not have blackjack. The insurance bet is lost.");

    text->setDefaultTextColor(Qt::white);
    text->setFont(QFont("times", 20));

    if(calculateHandValue(cCroupier) == 21){
        showAllCroupierCards();
        moneySave += insuranceBet * 2;
        money->setMoney(moneySave);
        qDebug() << "Krupier ma blackjacka! Gracz wygrywa ubezpieczenie 2:1.";
        gameOver("YOU WON INSURE");


    } else{
        text->setPos(width()/2-text->boundingRect().width()/2, 250);
        scene->addItem(text);
        QTimer::singleShot(2500, [text, this]() {
            scene->removeItem(text);  // Remove text from the scene
            delete text;              // Free memory
        });

    }
}

void Game::playAgain()
{

    tokenSet.clear();

    offsetTokens = 0;
    numberOfTokens = 0;

    standClicked = false;

    s1Check = false;
    s2Check = false;

    isGameOver = false;

    hitCoolDown = false;

    firstResult = "none";
    secondResult = "none";

    cardsToPlay.clear();

    playerCards.clear();
    croupierCards.clear();

    playerCardsSplitted1.clear();
    playerCardsSplitted2.clear();

    cPlayer.clear();
    cCroupier.clear();

    cPlayerSplitted1.clear();
    cPlayerSplitted2.clear();

    isSplitClicked = false;
    insuranceBet = 0;

    scene->clear();


    rateScreen();

}




void Game::start()
{


    int saveBet = bet->getBet();

    moneySave = money->getMoney();

    //moneySave -= saveBet;

    betb = saveBet;

    //qDebug() << moneySave << " " << betb;

    scene->clear();

    drawPanel(0, 0, 1000, scene->height()-150, "#2f4f4f", 1 , 0); //kolor tla
    drawPanel(0, scene->height()-150, 1000, 150, "#312d2d", 1, 0); //kolor dolnego panelu

    // Card *test = new Card("2Club", 2);

    // scene->addItem(test);

    // test->setPos(0,0);

    cardsToPlay = cards;

    if (cardsToPlay.size() < 2) {
        qDebug() << "Nie ma wystarczającej liczby kart do losowania.";
        return;
    }

    QString cardPlayer1 = drawCard(cardsToPlay);
    qDebug() << cardPlayer1;

    // Losowanie drugiej karty
    QString cardPlayer2 = drawCard(cardsToPlay);
    qDebug() << cardPlayer2;



    if (cardsToPlay.size() < 2) {
        qDebug() << "Nie ma wystarczającej liczby kart do losowania.";
        return;
    }

    actualHand = "player";

    QString cardCroupier1 = drawCard(cardsToPlay);
    qDebug() << cardCroupier1;

    // Losowanie drugiej karty
    QString cardCroupier2 = drawCard(cardsToPlay);
    qDebug() << cardCroupier2;

    // cardCroupier2 = "aceHeart.png";
    // cardCroupier1 = "10Heart.png";

    playerCards.push_back(cardPlayer1);
    playerCards.push_back(cardPlayer2);
    //playerCards.push_back("2Diamond");

    croupierCards.push_back(cardCroupier1);
    croupierCards.push_back(cardCroupier2);
    croupierCards.push_back("cardBack.png");

    initializeCards();

    //qDebug()<< calculateHandValue(cCroupier);

    bet = new Bet();

    scene->addItem(bet);

    bet->addBet(saveBet);

    bet->setPos(20, height()-195);




    if((cardCroupier2 == "aceClub.png" || cardCroupier2 == "aceDiamond.png" || cardCroupier2 == "aceHeart.png" || cardCroupier2 == "aceSpade.png") ){
        if(moneySave >= betb/2){
            insurance = new Button("INSURANCE");

            // Ustaw początkową pozycję przycisku poza ekranem (z lewej strony)
            insurance->setPos(-insurance->boundingRect().width(), 0);

            // Dodaj przycisk do sceny
            scene->addItem(insurance);

            // Utwórz animację przesunięcia przycisku
            QPropertyAnimation* animation = new QPropertyAnimation(insurance, "pos");
            animation->setDuration(1000); // czas trwania animacji w milisekundach (1 sekunda)
            animation->setStartValue(QPointF(-insurance->boundingRect().width(), 60)); // pozycja startowa (poza ekranem)
            animation->setEndValue(QPointF(40, 60)); // pozycja końcowa (na ekranie)
            animation->setEasingCurve(QEasingCurve::OutBounce); // efekt animacji (np. odbicie)
            animation->start(QAbstractAnimation::DeleteWhenStopped); // automatyczne usunięcie animacji po zakończeniu

            // Połączenie sygnału kliknięcia z funkcją insuranceF()
            connect(insurance, SIGNAL(clicked()), this, SLOT(insuranceF()));
        }
    }


    playerAmount = new PlayerAmount();

    playerAmount->setPos(700, 350+175/2-playerAmount->boundingRect().height()/2);

    scene->addItem(playerAmount);



    croupierAmount = new CroupierAmount();

    croupierAmount->setPos(700, 50+175/2-croupierAmount->boundingRect().height()/2);

    scene->addItem(croupierAmount);

    updateAmounts();


    money = new Money();

    money->setMoney(moneySave);

    scene->addItem(money);

    money->setPos(width()/2-money->boundingRect().width()/2, height()-195);

    volume = new Volume();
    scene->addItem(volume);

    if(isMuted) volume->setMute();


    quitBtn = new Quit();

    scene->addItem(quitBtn);

}




void Game::drawPanel(int x, int y, int width, int height, QColor color, double opacity, int radius)
{

    QPainterPath path;
    path.setFillRule(Qt::WindingFill);
    path.addRoundedRect(x, y, width, height, radius, radius);


    // Tworzenie QGraphicsPathItem
    QGraphicsPathItem *panel = new QGraphicsPathItem(path);
    panel->setPen(Qt::NoPen);  // Brak obramowania

    // Ustawienie koloru wypełnienia
    QBrush brush(color);
    panel->setBrush(brush);

    // Ustawienie przezroczystości
    panel->setOpacity(opacity);

    // Dodanie elementu do sceny
    scene->addItem(panel);
}
