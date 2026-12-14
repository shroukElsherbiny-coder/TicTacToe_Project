#include <iostream>
#include "Board.h"
using namespace std;
Board::Board(){
    for(int i=0; i<3; i++){
        for(int j=0; j<3; j++){
            grid[i][j]='-';
        }
    }
}
void Board::display(){
     for(int i=0; i<3; i++){
        for(int j=0; j<3; j++){
           cout<<grid[i][j]<<" ";
        }
        cout<<endl;
    }
}
bool Board::placeMark(int row, int col,char symbol){
    if(row<0||row>=3||col<0||col>=3){
        return false;
    }
    if(grid[row][col] != '-'){
        return false;
    }
    grid[row][col]=symbol;
    return true;
}
bool Board::checkWin(char symbol){
    for(int i=0; i<3; i++){
    if(grid[i][0]==symbol&&grid[i][1]==symbol&&grid[i][2]==symbol){
        return true;
    }
  }
  for(int j=0; j<3; j++){
    if(grid[0][j]==symbol&&grid[1][j]==symbol&&grid[2][j]==symbol){
        return true;
    }
  }
  if(grid[0][0]==symbol&&grid[1][1]==symbol&&grid[2][2]==symbol){
    return true;
  }
 if(grid[0][2]==symbol&&grid[1][1]==symbol&&grid[2][0]==symbol){
    return true;
 }
  return false;
}
bool Board::isFull(){
    for(int i=0; i<3; i++){
        for(int j=0; j<3; j++){
            if(grid[i][j]=='-'){
                return false;
            }
        }
    }
    return true;
}
void Board::reset()
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            grid[i][j] = '-';
        }
    }
}
