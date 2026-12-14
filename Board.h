#ifndef BOARD_H
#define BOARD_H
class Board{
    private: char grid[3][3];
    public: 
        Board();
        void display();
        bool placeMark(int row, int col, char symbol);
        bool checkWin(char symbol);
        bool isFull();
        void reset();
        char getCell(int r, int c) { return grid[r][c]; }

};
#endif