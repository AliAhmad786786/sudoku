#include <iostream>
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
int main() {
    sudoku game;
    newgame((&game));
    printboard(&game);
}