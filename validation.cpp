#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
struct sudoku{
    int board[9][9];
};
void newgame(sudoku *game) {
    for(int i=0;i<9;i++) {
        for (int j=0;j<9;j++) {
            game->board[i][j]=0;
        }
    }
}
void printboard(sudoku *game) {
    for (int i=0;i<9;i++) {
        for (int j=0;j<9;j++) {
            cout << game->board[i][j] << " ";
            if (j==2 || j==5)
                cout << " | ";
        }
        cout << endl;
        if (i==2 || i==5)
            cout << "_______________________" << endl;
    }
}
bool isvalid(sudoku *game, int row, int col, int num) {
    int r= (row/3)*3;
    int c= (col/3)*3;
    for (int i=0;i<9;i++) {
        if (game->board[i][col]==num) {
            return false;
        }
        if (game->board[row][i]==num) {
            return false;
        }
    }
    for (int boxr=r;boxr<r+3;boxr++) {
        for (int boxc=c;boxc<c+3;boxc++) {
            if (game->board[boxr][boxc]==num) {
                return false;
            }
        }
    }
    return true;
}
int main() {
    sudoku game;
    newgame((&game));
    printboard(&game);
}