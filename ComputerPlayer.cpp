#include "ComputerPlayer.h"

ComputerPlayer::ComputerPlayer(string playerName, char playerSymbol, Strategy* selectedStrategy)
    : Player(playerName, playerSymbol)
{
    strategy = selectedStrategy;
}

void ComputerPlayer::makeMove(Board& board)
{
    strategy->makeMove(board, symbol);
}