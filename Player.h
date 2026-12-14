#ifndef PLAYER_H
#define PLAYER_H
#include <string>
#include "Board.h"
using namespace std;
class Player{
    protected:
        string name;
        char symbol;
    public:
        Player(string playerName,char playerSymbol);
        virtual void makeMove(Board& board)=0;
        virtual ~Player() =default;
        char getSymbol(){
            return symbol;
        }
        string getName(){
            return name;
        }
};
#endif