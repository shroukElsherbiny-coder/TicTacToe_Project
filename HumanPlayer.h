#ifndef HUMANPLAYER_H
#define HUMANPLAYER_H
#include "Player.h"
#include "Board.h"
using namespace std;
class HumanPlayer: public Player{
public:
    HumanPlayer(string playerName, char playerSymbol);
    void makeMove(Board& board) override;
};
#endif