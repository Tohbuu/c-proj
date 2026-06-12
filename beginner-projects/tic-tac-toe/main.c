#include <stdio.h>
#include <stdbool.h>

#define SIZE 3

void initializeBoard(char board[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            board[row][col] = ' ';
        }
    }
}

void displayBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf(" %c ", board[row][col]);
            if (col < SIZE - 1) {
                printf("|");
            }
        }
        printf("\n");
        if (row < SIZE - 1) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

bool checkWin(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return true;
        }
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            return true;
        }
    }

    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return true;
    }

    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
        return true;
    }

    return false;
}

bool boardFull(char board[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (board[row][col] == ' ') {
                return false;
            }
        }
    }

    return true;
}

int main(void) {
    char board[SIZE][SIZE];
    char currentPlayer = 'X';
    int row;
    int col;

    initializeBoard(board);

    printf("Tic-Tac-Toe\n");
    printf("Enter row and column numbers from 1 to 3.\n");

    while (true) {
        displayBoard(board);
        printf("Player %c, enter row and column: ", currentPlayer);

        if (scanf("%d %d", &row, &col) != 2) {
            printf("Invalid input. Please enter two numbers.\n");
            return 1;
        }

        if (row < 1 || row > 3 || col < 1 || col > 3) {
            printf("Row and column must be between 1 and 3.\n");
            continue;
        }

        row--;
        col--;

        if (board[row][col] != ' ') {
            printf("That cell is already taken. Try again.\n");
            continue;
        }

        board[row][col] = currentPlayer;

        if (checkWin(board, currentPlayer)) {
            displayBoard(board);
            printf("Player %c wins!\n", currentPlayer);
            break;
        }

        if (boardFull(board)) {
            displayBoard(board);
            printf("It's a draw!\n");
            break;
        }

        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    return 0;
}
