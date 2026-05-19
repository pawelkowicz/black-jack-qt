#ifndef GAME_H
#define GAME_H

#include "Info.h"
#include "QGraphicsView"
#include "QGraphicsRectItem"
#include "Token.h"
#include "Money.h"
#include "Bet.h"
#include "Button.h"
#include <QMediaPlayer>
#include "Card.h"
#include "PlayerAmount.h"
#include "CroupierAmount.h"
#include "Volume.h"
#include "Quit.h"

class Game: public QGraphicsView{
    Q_OBJECT

public:
    Game(QWidget *parent = NULL);

    QGraphicsScene *scene;

    void displayMainMenu();



    Money *money;

    Bet *bet;

    double betb;

    void updateVisibleTokens();
    void addToken(int value);
    void removeLastToken();

    void toggleBetBtn();


    int offsetTokens = 0; //DLA TOKENOW

    Token *one;
    Token *five;
    Token *ten;
    Token *twntyfive;
    Token *hundret;
    Token *fivehundret;

    void animateTokenEntry(Token *token, QPointF finalPos, int delay);


    int numberOfTokens = 0;

    Button *betBtn;

    QVector <Token*> tokenSet;

    QVector<QString> cards = {
        "2Club.png", "2Diamond.png", "2Heart.png", "2Spade.png",
        "3Club.png", "3Diamond.png", "3Heart.png", "3Spade.png",
        "4Club.png", "4Diamond.png", "4Heart.png", "4Spade.png",
        "5Club.png", "5Diamond.png", "5Heart.png", "5Spade.png",
        "6Club.png", "6Diamond.png", "6Heart.png", "6Spade.png",
        "7Club.png", "7Diamond.png", "7Heart.png", "7Spade.png",
        "8Club.png", "8Diamond.png", "8Heart.png", "8Spade.png",
        "9Club.png", "9Diamond.png", "9Heart.png", "9Spade.png",
        "10Club.png", "10Diamond.png", "10Heart.png", "10Spade.png",
        "aceClub.png", "aceDiamond.png", "aceHeart.png", "aceSpade.png",
        "jackClub.png", "jackDiamond.png", "jackHeart.png", "jackSpade.png",
        "queenClub.png", "queenDiamond.png", "queenHeart.png", "queenSpade.png",
        "kingClub.png", "kingDiamond.png", "kingHeart.png", "kingSpade.png"
    };


    PlayerAmount *playerAmount;
    PlayerAmount *playerAmount2; // jesli split
    CroupierAmount *croupierAmount;

    // int playerAmount;
    //int croupierAmount;

    void updateAmounts();

    int calculateHandValue(QVector <Card *> hand);

    QVector <QString> cardsToPlay;

    QString drawCard(QVector<QString>&cardFileNames);

    QVector<QString> playerCards;
    QVector<QString> croupierCards;

    QVector<QString> playerCardsSplitted1;
    QVector<QString> playerCardsSplitted2;

    void initializeCards();




    QVector <Card *> cPlayer;
    QVector <Card *> cCroupier;

    QVector <Card *> cPlayerSplitted1;
    QVector <Card *> cPlayerSplitted2;

    Button *hit;
    Button *stand;
    Button *doubleDown;
    Button *split;
    Button *insurance;

    bool standClicked = false;

    bool s1Check = false;
    bool s2Check = false;

    bool hitCoolDown = false;

    void addCroupierCard();

    void checkWin();


    QString firstResult = "none";
    QString secondResult = "none";

    void initializeButtons();
    void animateButtonEntry(Button* button, QPointF finalPos, int delay);

    void processCroupierTurn(bool g);

    void showAllCroupierCards();

    QString checkValue(QString card);

    bool isSplit();

    bool isSplitClicked = false;

    QString actualHand;

    void gameOver(QString result);

    int isGameOver = false;

    double moneySave = 50;

    double insuranceBet;

    QMediaPlayer *music;
    QMediaPlayer *chipSound;
    QMediaPlayer *cardDealSound;

    Volume *volume;
    QAudioOutput *chipAudioOutput;
    QAudioOutput *cardDealAudioOutput;

    bool isMuted = false;

    Quit *quitBtn;

    Info *info;

    void resetGame();

public slots:
    void rateScreen();

    void start();

    void hitF(QVector<Card*>& cX, QVector<QString>& xCards);

    void hitFBtn();
    void standF();
    void doubleDownF();
    void splitF();
    void insuranceF();

    void playAgain();

private:
    void drawPanel(int x, int y, int width, int height, QColor color, double opacity, int radius);
    int maxVisibleTokens = 25; // Domyślnie 6 tokenów widocznych
    int tokenSpacing = 15;    // Domyślnie 15 pikseli odstępu


};

#endif // GAME_H
