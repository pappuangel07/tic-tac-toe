#include <iostream>
using namespace std;

char board[3][3];
char currentPlayer;

// ---------- Function to Initialize Board ----------
void initializeBoard() {
    char ch = '1';

    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            board[i][j] = ch++;
        }
    }
}

// ---------- Function to Display Board ----------
void displayBoard() {
    cout << "\n";
    for(int i = 0; i < 3; i++) {
        cout << " ";
        for(int j = 0; j < 3; j++) {
            cout << board[i][j];

            if(j < 2)
                cout << " | ";
        }

        if(i < 2)
            cout << "\n-----------\n";
    }
    cout << "\n";
}

// ---------- Function to Change Turn ----------
void switchPlayer() {
    if(currentPlayer == 'X')
        currentPlayer = 'O';
    else
        currentPlayer = 'X';
}

// ---------- Function to Make Move ----------
bool makeMove(int choice) {
    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;

    if(choice < 1 || choice > 9)
        return false;

    if(board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = currentPlayer;
        return true;
    }

    return false;
}

// ---------- Function to Check Winner ----------
bool checkWinner() {

    // Rows
    for(int i = 0; i < 3; i++) {
        if(board[i][0] == board[i][1] &&
           board[i][1] == board[i][2])
            return true;
    }

    // Columns
    for(int i = 0; i < 3; i++) {
        if(board[0][i] == board[1][i] &&
           board[1][i] == board[2][i])
            return true;
    }

    // Diagonals
    if(board[0][0] == board[1][1] &&
       board[1][1] == board[2][2])
        return true;

    if(board[0][2] == board[1][1] &&
       board[1][1] == board[2][0])
        return true;

    return false;
}

// ---------- Function to Check Draw ----------
bool checkDraw() {
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            if(board[i][j] != 'X' && board[i][j] != 'O')
                return false;
        }
    }
    return true;
}

// ---------- Main Function ----------
int main() {
    char replay;

    do {
        initializeBoard();
        currentPlayer = 'X';
        int choice;

        while(true) {
            displayBoard();

            cout << "\nPlayer " << currentPlayer
                 << ", Enter Position (1-9): ";
            cin >> choice;

            if(!makeMove(choice)) {
                cout << "\nInvalid Move! Try Again.\n";
                continue;
            }

            if(checkWinner()) {
                displayBoard();
                cout << "\nPlayer " << currentPlayer
                     << " Wins!\n";
                break;
            }

            if(checkDraw()) {
                displayBoard();
                cout << "\nGame Draw!\n";
                break;
            }

            switchPlayer();
        }

        cout << "\nDo you want to play again? (Y/N): ";
        cin >> replay;

    } while(replay == 'Y' || replay == 'y');

    cout << "\nThank You for Playing!\n";

    return 0;
}