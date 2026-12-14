#ifndef RANDOMSTRATEGY_H
#define RANDOMSTRATEGY_H

#include "Strategy.h"

class RandomStrategy : public Strategy
{
public:
    void makeMove(Board& board, char symbol) override;
};

#endif