#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h>
using namespace std;
int count=0;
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
            if (game->board[i][j]!=0) {
                cout <<"\033[34m"<<game->board[i][j]<<"\033[0m ";
            } else {
                cout << game->board[i][j] << " ";
            }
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
bool cellsfilled(sudoku *game, int n) {
    int count = 0;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (game->board[i][j] != 0) {
                count++;
            }
        }
    }
    return count < n;
}
void random(sudoku *game, int n) {
    int attempts = 0;
    do {
        int row = rand() % 9;
        int col = rand() % 9;
        int num = (rand() % 9) + 1;
        if (game->board[row][col] == 0 && isvalid(game, row, col, num)) {
            game->board[row][col] = num;
        }
        attempts++;
    } while (cellsfilled(game, n) && attempts < 10000);
}
int main() {
    int col,row,value;
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode=0;
    GetConsoleMode(hOut,&dwMode);
    SetConsoleMode(hOut,dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    srand(time(0));
    sudoku game;
    newgame(&game);
    int n=30;
    random(&game,n);
    printboard(&game);
    do {
        cout << "Enter column number:";
        cin >> col;
        cout << "Enter row number:";
        cin >> row;
        do{
            cout << "Enter a valid value:";
            cin >> value;
            if (value>=1 && value<=9)
                break;
            }while (true);
        if (game.board[row-1][col-1]==0) {
            game.board[row-1][col-1]=value;
            printboard(&game);
        }
    }while (true);
}