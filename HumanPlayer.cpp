#include "HumanPlayer.h"
#include <iostream>
using namespace std;
HumanPlayer::HumanPlayer(string playerName, char playerSymbol): Player(playerName,playerSymbol){

}
void HumanPlayer::makeMove(Board& board){
    int row,col;
    cout<<name<<",enter row and column: ";
    cin>>row>>col;
    row--;
    col--;
    if(! board.placeMark(row,col,symbol)){
        cout<<"Invalid move! Try again."<<endl;
        makeMove(board);
    }
}