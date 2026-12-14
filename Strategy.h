#ifndef STRATEGY_H
#define STRATEGY_H

#include "Board.h"

class Strategy
{
public:
    virtual void makeMove(Board& board, char symbol) = 0;

    virtual ~Strategy() = default;
};

#endif