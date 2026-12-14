#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "Player.h"

class Game
{
private:
    Board board;
    Player* player1;
    Player* player2;
    int player1Score;
    int player2Score;
    int startingPlayer;

public:
    Game(Player* p1, Player* p2);
    void start();
    void resetScore();
    void setStartingPlayer(int player);
};

#endif