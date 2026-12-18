#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <fstream>
using namespace std;

int count=0;
struct sudoku{
    int board[9][9];
    int lives=3;
    int hint=3;
};
void newgame(sudoku *game) {
    for(int i=0;i<9;i++) {
        for (int j=0;j<9;j++) {
            game->board[i][j]=0;
        }
    }
}
void printboard(sudoku *game) {
    cout << "_______________________              Lives: " <<game->lives<<endl;
    \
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
        if (i==2)
            cout << "_______________________              10 to save game" << endl;
        if (i==5) {
            cout << "_______________________              11 for hint" << game->hint << endl;
        }
    }
    cout << "_______________________              0 to exit game" << endl;
}

bool isvalid(sudoku *game, int row, int col, int num) {
    int r= (row/3)*3;
    int c= (col/3)*3;
    for (int i=0;i<9;i++) {
        if (i != row && game->board[i][col]==num) {
            return false;
        }
        if (i != col && game->board[row][i]==num) {
            return false;
        }
    }
    for (int boxr=r;boxr<r+3;boxr++) {
        for (int boxc=c;boxc<c+3;boxc++) {
            if ( !(boxr == row && boxc == col) && game->board[boxr][boxc]==num) {
                return false;
            }
        }
    }
    return true;
}
bool random(sudoku *game) {
    for (int r=0;r<9;r++) {
        for (int c=0;c<9;c++) {
            if (game->board[r][c]==0) {
                int nums[9]={1,2,3,4,5,6,7,8,9};
                for (int i=8;i>0;i--) {
                    int j=rand()%(i+1);
                    int temp=nums[i];
                    nums[i]=nums[j];
                    nums[j]=temp;
                }
                for (int i=0;i<9;i++) {
                    int num=nums[i];
                    if (isvalid(game,r,c,num)) {
                        game->board[r][c]=num;
                        if (random(game)) {
                            return true;
                        }
                        game->board[r][c]=0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}

void hidecells(sudoku *game, int blanks) {
    if (blanks<0) blanks=0;
    if (blanks>81) blanks=81;
    int removed=0;
    while (removed<blanks) {
        int r=rand()%9;
        int c=rand()%9;
        if (game->board[r][c]!=0) {
            game->board[r][c]=0;
            removed++;
        }
    }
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

bool wincheck(sudoku *game) {
    for (int i=0;i<9;i++) {
        for (int j=0;j<9;j++) {
            if (game->board[i][j]==0) {
                return false;
            }
        }
    }
    for (int i=0;i<9;i++) {
        for (int j=0;j<9;j++) {
            if (! isvalid(game, i, j, game->board[i][j])) {
                return false;
            }
        }
    }
    return true;
}
void savegame(sudoku *game) {
    ofstream file("game.txt");
    for(int i=0;i<9;i++) {
        for (int j=0;j<9;j++) {
            file << game->board[i][j] << " ";
        }
    }
    file << game->lives;
    cout << "Game saved!" << endl;
}

void loadgame(sudoku *game) {
    ifstream file("game.txt");
    if (!file) {
        cout << "No saved game found!" << endl;
        return;
    }
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            file >> game->board[i][j];
        }
    }
    if (!(file >> game->lives >> game->hint)) {
        game->lives = 3;
        game->hint = 3;
    }
    cout << "Game loaded!" << endl;
    printboard(game);
}
void difficulty(sudoku *game) {
    int c;
    cout << "Select difficulty level:" << endl
    << "1: Easy" << endl
    << "2: Medium" << endl
    << "3: Hard" << endl;
    cin >> c;
    random(game);
    switch (c) {
        case 1: {
            hidecells(game, 20);
            printboard(game);
            break;
        }
        case 2:
        {
            hidecells(game, 27);
            printboard(game);
            break;
        }
        case 3:
        {
            hidecells(game, 35);
            printboard(game);
            break;
        }
    }


}
void givehint(sudoku *game) {
    if (game->hint<=0) {
        cout<<"No Hints Remaining!"<<endl;
        return;
    }
    sudoku temp= *game;
    if (!random(&temp)) {
        cout<<"No Valid Hint"<<endl;
        return;
    }
    for (int r=0;r<9;r++) {
        for (int c=0;c<9;c++) {
           if (game->board[r][c]==0) {
               game->board[r][c]=temp.board[r][c];
               game->hint--;
               cout<<"Hint placed at a column "<< c+1 << ", row "<< r+1 << endl;
               printboard(game);
               return;
           }
        }
    }
}



int main() {
    int col, row, value;
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    srand(time(0));
    sudoku game;
    newgame(&game);
    int choice;
    cout << "MENU" << endl
    << "1: New game" << endl
    << "2: Load game" << endl
    << "3: Exit" << endl;
    cin >> choice;
    switch (choice) {
        case 1: {
            difficulty(&game);
            break;
        }
        case 2:
        {
            loadgame(&game);
            break;
        }
        case 3:
            return 0;
    }
    do {
        cout << "Enter column number (1-9): ";
        cin >> col;
        if (col==10) {
            savegame(&game);
            continue;
        }
        if (col==11) {
            givehint(&game);
            if (wincheck(&game)) {
                cout<<"Congrats You Won!"<<endl;
                break;
            }
            continue;
        }
        if (col==0) {
            return 0;
        }
        cout << "Enter row number (1-9): ";
        cin >> row;
        if (row < 1 || row > 9 || col < 1 || col > 9) {
            cout << "Row and column must be between 1 and 9"<<endl;
            continue;
        }
        do {
            cout << "Enter a valid value (1-9): ";
            cin >> value;
            if (value >= 1 && value <= 9) {
                break;
            }
        } while (true);

        int r = row - 1;
        int c = col - 1;
        if (game.board[r][c] != 0) {
            cout << "Cell is already filled"<<endl;
            continue;
        }
        if (!isvalid(&game, r, c, value)) {
            game.lives--;
            if (game.lives <=0){
                cout << "Duplicate found! No Lives left Game over..."<<endl;
                break;
            }
            cout<<"Duplicate found! Lives Remaining: "<<game.lives<<endl;
            continue;
        }

        game.board[r][c] = value;
        printboard(&game);

        if (wincheck(&game)) {
            cout << "Congratulations! You Won! "<<endl;
            break;
        }
    } while (true);

    return 0;
}