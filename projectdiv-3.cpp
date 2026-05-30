#include <iostream>

using namespace std;

// Function prototypes
void displayBoard(const char board[3][3]);
bool makeMove(char board[3][3], int choice, char player);
bool checkWin(const char board[3][3], char player);
bool checkDraw(const char board[3][3]);
void resetBoard(char board[3][3]);

int main() {
    char board[3][3];
    char currentPlayer = 'X';
    char replayChoice;
    bool gameWon = false;
    bool gameDraw = false;

    cout << "=================================\n";
    cout << "   Welcome to C++ Tic Tac Toe!   \n";
    cout << "=================================\n";

    do {
        // Initialize or reset the board
        resetBoard(board);
        gameWon = false;
        gameDraw = false;
        currentPlayer = 'X'; // 'X' always starts

        // Main game loop
        while (!gameWon && !gameDraw) {
            displayBoard(board);
            int choice;
            cout << "Player " << currentPlayer << ", enter a position (1-9): ";
            cin >> choice;

            // Validate and apply the move
            if (makeMove(board, choice, currentPlayer)) {
                // Check for a winner
                gameWon = checkWin(board, currentPlayer);
                
                if (gameWon) {
                    displayBoard(board);
                    cout << "\nCongratulations! Player " << currentPlayer << " wins!\n";
                } else {
                    // Check for a draw
                    gameDraw = checkDraw(board);
                    if (gameDraw) {
                        displayBoard(board);
                        cout << "\nIt's a draw!\n";
                    } else {
                        // Switch players: if 'X', change to 'O', and vice versa
                        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
                    }
                }
            } else {
                cout << "Invalid move! Spot already taken or out of bounds. Try again.\n";
            }
        }

        // Replay Option
        cout << "\nDo you want to play again? (y/n): ";
        cin >> replayChoice;

    } while (replayChoice == 'y' || replayChoice == 'Y');

    cout << "\nThanks for playing! Goodbye.\n";
    return 0;
}

// Dynamically displays the current state of the board
void displayBoard(const char board[3][3]) {
    cout << "\n";
    cout << " " << board[0][0] << " | " << board[0][1] << " | " << board[0][2] << " \n";
    cout << "---|---|---\n";
    cout << " " << board[1][0] << " | " << board[1][1] << " | " << board[1][2] << " \n";
    cout << "---|---|---\n";
    cout << " " << board[2][0] << " | " << board[2][1] << " | " << board[2][2] << " \n";
    cout << "\n";
}

// Initializes the board spots with numbers 1-9
void resetBoard(char board[3][3]) {
    char initialValue = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = initialValue++;
        }
    }
}

// Maps player choice (1-9) to 2D array indices and places the marker
bool makeMove(char board[3][3], int choice, char player) {
    // Determine row and column from a single number (1-9)
    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;

    // Check if the choice is valid and the cell isn't already taken by 'X' or 'O'
    if (choice >= 1 && choice <= 9 && board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = player;
        return true;
    }
    return false;
}

// Checks rows, columns, and diagonals for a win condition
bool checkWin(const char board[3][3], char player) {
    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) || // Rows
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))   // Columns
            return true;
    }

    // Check diagonals
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return true;
    }

    return false;
}

// Checks if the board is full (Draw condition)
bool checkDraw(const char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            // If any cell still holds its initial number digit, the game isn't a draw yet
            if (board[i][i] != 'X' && board[i][j] != 'O') {
                return false; 
            }
        }
    }
    return true;
}