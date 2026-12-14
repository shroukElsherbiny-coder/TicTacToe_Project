#include <iostream>
#include <cstdlib>
#include "RandomStrategy.h"

using namespace std;

void RandomStrategy::makeMove(Board& board, char symbol)
{
    if (board.isFull())
        return;

    int row, col;

    do
    {
        row = rand() % 3;
        col = rand() % 3;
    }
    while (!board.placeMark(row, col, symbol));

    cout << "Computer played!" << endl;
}