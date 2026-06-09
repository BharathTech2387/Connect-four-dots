#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int ROWS = 6;
const int COLS = 7;
char board[ROWS][COLS];


void initializeBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '.';
        }
    }
}


void printBoard() {
    cout << "\n  1   2   3   4   5   6   7\n";
    cout << "-----------------------------\n";
    for (int i = 0; i < ROWS; i++) {
        cout << "| ";
        for (int j = 0; j < COLS; j++) {
            cout << board[i][j] << " | ";
        }
        cout << "\n-----------------------------\n";
    }
}


int getAvailableRow(int col) {
    for (int i = ROWS - 1; i >= 0; i--) {
        if (board[i][col] == '.') {
            return i;
        }
    }
    return -1; 
}


bool isBoardFull() {
    for (int j = 0; j < COLS; j++) {
        if (board[0][j] == '.') return false;
    }
    return true;
}


bool checkWin(char player) {
    // 1. Horizontal verification
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS - 3; j++) {
            if (board[i][j] == player && board[i][j+1] == player && 
                board[i][j+2] == player && board[i][j+3] == player) {
                return true;
            }
        }
    }

    // 2. Vertical verification
    for (int i = 0; i < ROWS - 3; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == player && board[i+1][j] == player && 
                board[i+2][j] == player && board[i+3][j] == player) {
                return true;
            }
        }
    }

  
    for (int i = 3; i < ROWS; i++) {
        for (int j = 0; j < COLS - 3; j++) {
            if (board[i][j] == player && board[i-1][j+1] == player && 
                board[i-2][j+2] == player && board[i-3][j+3] == player) {
                return true;
            }
        }
    }

    
    for (int i = 0; i < ROWS - 3; i++) {
        for (int j = 0; j < COLS - 3; j++) {
            if (board[i][j] == player && board[i+1][j+1] == player && 
                board[i+2][j+2] == player && board[i+3][j+3] == player) {
                return true;
            }
        }
    }

    return false;
}

int main() {
    initializeBoard();
    char currentPlayer = 'X'; // Player 1 is X, Player 2 is O
    bool gameWon = false;

    cout << "=== Welcome to Connect Four C++ ===" << endl;

    while (!gameWon && !isBoardFull()) {
        printBoard();
        int chosenColumn;
        cout << "Player " << currentPlayer << ", choose a column (1-7): ";
        cin >> chosenColumn;

        // Input validation sequence
        chosenColumn--; // Shift index matching 0 to 6 logic
        if (chosenColumn < 0 || chosenColumn >= COLS) {
            cout << "Invalid column! Choose between 1 and 7.\n";
            continue;
        }

        int targetRow = getAvailableRow(chosenColumn);
        if (targetRow == -1) {
            cout << "That column is already full! Try a different one.\n";
            continue;
        }

        
        board[targetRow][chosenColumn] = currentPlayer;

     
        if (checkWin(currentPlayer)) {
            gameWon = true;
            printBoard();
            cout << "\nCongratulations! Player " << currentPlayer << " wins the match!\n";
            break;
        }

        
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    if (!gameWon && isBoardFull()) {
        printBoard();
        cout << "\nThe game ends in a tie! The board is completely full.\n";
    }

    return 0;
}
