#ifndef MINIMAXSTRATEGY_H
#define MINIMAXSTRATEGY_H

#include "Strategy.h"

class MinimaxStrategy : public Strategy
{
public:
    void makeMove(Board& board, char symbol) override;

private:
    int minimax(Board& board, bool isMaximizing,
                char computerSymbol, char humanSymbol);
};

#endif