#include <iostream>
#include <cstdlib>
#include "MediumStrategy.h"

using namespace std;

void MediumStrategy::makeMove(Board& board, char symbol)
{
    char opponent = (symbol == 'X') ? 'O' : 'X';

    // Try to win
    for (int r = 0; r < 3; r++)
    {
        for (int c = 0; c < 3; c++)
        {
            Board temp = board;

            if (temp.placeMark(r, c, symbol) && temp.checkWin(symbol))
            {
                board.placeMark(r, c, symbol);
                cout << "Computer played!" << endl;
                return;
            }
        }
    }

    // Try to block the opponent
    for (int r = 0; r < 3; r++)
    {
        for (int c = 0; c < 3; c++)
        {
            Board temp = board;

            if (temp.placeMark(r, c, opponent) && temp.checkWin(opponent))
            {
                board.placeMark(r, c, symbol);
                cout << "Computer played!" << endl;
                return;
            }
        }
    }

    // Random move
    int row, col;

    do
    {
        row = rand() % 3;
        col = rand() % 3;
    }
    while (!board.placeMark(row, col, symbol));

    cout << "Computer played!" << endl;
}