#include "Game.h"

#include <QApplication>

Game *game;

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);


    a.setWindowIcon(QIcon(":/icons/icon.ico"));

    game = new Game();

    game->show();

    game->displayMainMenu();

    return a.exec();
}
