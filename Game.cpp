#include "Game.h"
#include <iostream>
Game::Game(Player* p1, Player* p2)
{
    player1 = p1;
    player2 = p2;

    player1Score = 0;
    player2Score = 0;
    startingPlayer =1;
}
void Game::start()
{
    char playAgain = 'y';

    while (playAgain == 'y' || playAgain == 'Y')
    {
        board.reset();

        int currentPlayer = startingPlayer;
        bool roundFinished = false;

        while (!board.isFull() && !roundFinished)
        {
            Player* current;

            if (currentPlayer == 1)
                current = player1;
            else
                current = player2;

            current->makeMove(board);
            board.display();

            if (board.checkWin(current->getSymbol()))
            {
                cout << current->getName() << " wins!" << endl;

                if (currentPlayer == 1)
                    player1Score++;
                else
                    player2Score++;

                roundFinished = true;
            }
            else
            {
                if (currentPlayer == 1)
                    currentPlayer = 2;
                else
                    currentPlayer = 1;
            }
        }

        if (!roundFinished)
            cout << "Game is a draw!" << endl;

        cout << "\n===== SCORE BOARD =====" << endl;
        cout << player1->getName() << ": " << player1Score << endl;
        cout << player2->getName() << ": " << player2Score << endl;

        int choice;

cout << "\n1. Play another round" << endl;
cout << "2. Reset score" << endl;
cout << "3. Exit" << endl;

cin >> choice;

if (choice == 2)
{
    resetScore();
    playAgain = 'y';
}
else if (choice == 1)
{
    playAgain = 'y';
}
else
{
    playAgain = 'n';
}
    }
}
void Game::resetScore(){
    player1Score =0;
    player2Score =0;
    cout<<"Score has been reset!"<< endl; 
}
void Game::setStartingPlayer(int player)
{
    if (player == 1 || player == 2)
    {
        startingPlayer = player;
    }
}