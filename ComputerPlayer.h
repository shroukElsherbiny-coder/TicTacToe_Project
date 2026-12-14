#ifndef COMPUTERPLAYER_H
#define COMPUTERPLAYER_H

#include "Player.h"
#include "Strategy.h"

class ComputerPlayer : public Player
{
private:
    Strategy* strategy;

public:
    ComputerPlayer(string playerName, char playerSymbol, Strategy* selectedStrategy);

    void makeMove(Board& board) override;
~ComputerPlayer() override  =default;
};

#endif