#include <iostream>
#include "MinimaxStrategy.h"

using namespace std;

int MinimaxStrategy::minimax(Board& board, bool isMaximizing,
                             char computerSymbol, char humanSymbol)
{
    if (board.checkWin(computerSymbol))
        return 10;

    if (board.checkWin(humanSymbol))
        return -10;

    if (board.isFull())
        return 0;

    if (isMaximizing)
    {
        int bestScore = -1000;

        for (int r = 0; r < 3; r++)
        {
            for (int c = 0; c < 3; c++)
            {
                Board temp = board;

                if (temp.placeMark(r, c, computerSymbol))
                {
                    int score = minimax(temp, false,
                                        computerSymbol, humanSymbol);

                    if (score > bestScore)
                        bestScore = score;
                }
            }
        }

        return bestScore;
    }
    else
    {
        int bestScore = 1000;

        for (int r = 0; r < 3; r++)
        {
            for (int c = 0; c < 3; c++)
            {
                Board temp = board;

                if (temp.placeMark(r, c, humanSymbol))
                {
                    int score = minimax(temp, true,
                                        computerSymbol, humanSymbol);

                    if (score < bestScore)
                        bestScore = score;
                }
            }
        }

        return bestScore;
    }
}

void MinimaxStrategy::makeMove(Board& board, char symbol)
{
    char humanSymbol = (symbol == 'X') ? 'O' : 'X';

    int bestScore = -1000;
    int bestRow = -1;
    int bestCol = -1;

    for (int r = 0; r < 3; r++)
    {
        for (int c = 0; c < 3; c++)
        {
            Board temp = board;

            if (temp.placeMark(r, c, symbol))
            {
                int score = minimax(temp, false,
                                    symbol, humanSymbol);

                if (score > bestScore)
                {
                    bestScore = score;
                    bestRow = r;
                    bestCol = c;
                }
            }
        }
    }

    if (bestRow != -1)
        board.placeMark(bestRow, bestCol, symbol);

    cout << "Computer played!" << endl;
}