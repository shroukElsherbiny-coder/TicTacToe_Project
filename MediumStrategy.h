#ifndef MEDIUMSTRATEGY_H
#define MEDIUMSTRATEGY_H

#include "Strategy.h"

class MediumStrategy : public Strategy
{
public:
    void makeMove(Board& board, char symbol) override;
};

#endif