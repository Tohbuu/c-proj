#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <ncurses.h>

#define BOARD_SIZE 3

#define ANSI_RESET "\033[0m"
#define ANSI_BOLD "\033[1m"
#define ANSI_DIM "\033[2m"
#define ANSI_CYAN "\033[36m"
#define ANSI_GREEN "\033[32m"
#define ANSI_YELLOW "\033[33m"
#define ANSI_MAGENTA "\033[35m"
#define MENU_WIDTH 62

enum {
    COLOR_TITLE = 1,
    COLOR_OPTION_ONE,
    COLOR_OPTION_TWO,
    COLOR_OPTION_THREE,
    COLOR_OPTION_FOUR,
    COLOR_HINT
};

static int readLine(char *buffer, size_t size);
static void runPickerMenu(void);
static void initColors(int theme);

static void initColors(int theme) {
    start_color();
    use_default_colors();

    if (theme == 0) {
        init_pair(COLOR_TITLE, COLOR_CYAN, -1);
        init_pair(COLOR_OPTION_ONE, COLOR_CYAN, -1);
        init_pair(COLOR_OPTION_TWO, COLOR_GREEN, -1);
        init_pair(COLOR_OPTION_THREE, COLOR_YELLOW, -1);
        init_pair(COLOR_OPTION_FOUR, COLOR_MAGENTA, -1);
        init_pair(COLOR_HINT, COLOR_WHITE, -1);
    } else {
        /* high contrast theme */
        init_pair(COLOR_TITLE, COLOR_WHITE, COLOR_BLUE);
        init_pair(COLOR_OPTION_ONE, COLOR_BLACK, COLOR_CYAN);
        init_pair(COLOR_OPTION_TWO, COLOR_BLACK, COLOR_GREEN);
        init_pair(COLOR_OPTION_THREE, COLOR_BLACK, COLOR_YELLOW);
        init_pair(COLOR_OPTION_FOUR, COLOR_BLACK, COLOR_MAGENTA);
        init_pair(COLOR_HINT, COLOR_WHITE, COLOR_BLACK);
    }
}

static void clearScreen(void) {
    printf("\033[2J\033[H");
}

static void pauseForEnter(void) {
    char buffer[8];

    printf("\nPress Enter to return to the menu...");
    fflush(stdout);
    readLine(buffer, sizeof(buffer));
}

static void printLine(char edge, int width) {
    printf("%c", edge);
    for (int i = 0; i < width; i++) {
        printf("-");
    }
    printf("%c\n", edge);
}

static void printCentered(const char *text, int width) {
    int length = (int) strlen(text);
    int padding = width - length;
    int left = padding / 2;
    int right = padding - left;

    printf("|");
    for (int i = 0; i < left; i++) {
        printf(" ");
    }
    printf("%s", text);
    for (int i = 0; i < right; i++) {
        printf(" ");
    }
    printf("|\n");
}

static void drawAsciiBanner(void) {
    const char *banner[] = {
        "  ____ ____  ____      _             _   _           _ ",
        " / ___|  _ \\|  _ \\ ___| | ___   ___ | |_(_) ___ __ _| |",
        "| |   | |_) | |_) / _ \\ |/ _ \\ / _ \\| __| |/ __/ _` | |",
        "| |___|  __/|  __/  __/ | (_) | (_) | |_| | (_| (_| | |",
        " \\____|_|   |_|   \\___|_|\\___/ \\___/ \\__|_|\\___\\__,_|_|"
    };
    int bannerCount = (int) (sizeof(banner) / sizeof(banner[0]));

    for (int i = 0; i < bannerCount; i++) {
        mvprintw(1 + i, (COLS - (int) strlen(banner[i])) / 2, "%s", banner[i]);
    }
}

static void drawBorder(int starty, int startx, int height, int width) {
    mvaddch(starty, startx, ACS_ULCORNER);
    mvaddch(starty, startx + width - 1, ACS_URCORNER);
    mvaddch(starty + height - 1, startx, ACS_LLCORNER);
    mvaddch(starty + height - 1, startx + width - 1, ACS_LRCORNER);
    mvhline(starty, startx + 1, ACS_HLINE, width - 2);
    mvhline(starty + height - 1, startx + 1, ACS_HLINE, width - 2);
    mvvline(starty + 1, startx, ACS_VLINE, height - 2);
    mvvline(starty + 1, startx + width - 1, ACS_VLINE, height - 2);
}

static int readLine(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin) == NULL) {
        return 0;
    }

    return 1;
}

static int readInt(const char *prompt, int *value) {
    char buffer[64];
    char extra;

    while (1) {
        printf("%s", prompt);
        if (!readLine(buffer, sizeof(buffer))) {
            return 0;
        }

        if (sscanf(buffer, "%d %c", value, &extra) == 1) {
            return 1;
        }

        printf("Invalid input. Please enter a whole number.\n");
    }
}

static int readDouble(const char *prompt, double *value) {
    char buffer[64];
    char extra;

    while (1) {
        printf("%s", prompt);
        if (!readLine(buffer, sizeof(buffer))) {
            return 0;
        }

        if (sscanf(buffer, "%lf %c", value, &extra) == 1) {
            return 1;
        }

        printf("Invalid input. Please enter a number.\n");
    }
}

static int readOperator(const char *prompt, char *operation) {
    char buffer[64];
    char extra;

    while (1) {
        printf("%s", prompt);
        if (!readLine(buffer, sizeof(buffer))) {
            return 0;
        }

        if (sscanf(buffer, " %c %c", operation, &extra) == 1) {
            if (*operation == '+' || *operation == '-' || *operation == '*' || *operation == '/') {
                return 1;
            }

            printf("Unsupported operator. Use +, -, *, or /.\n");
            continue;
        }

        printf("Invalid operator. Try again.\n");
    }
}

static void runCalculator(void) {
    double firstNumber;
    double secondNumber;
    char operation;
    double result;

    clearScreen();
    printf(ANSI_BOLD ANSI_CYAN "Simple Calculator" ANSI_RESET "\n");
    printf(ANSI_DIM "Enter an expression like: 12.5 + 3\n" ANSI_RESET);

    if (!readDouble("Enter first number: ", &firstNumber)) {
        return;
    }

    if (!readOperator("Enter operator: ", &operation)) {
        return;
    }

    if (!readDouble("Enter second number: ", &secondNumber)) {
        return;
    }

    switch (operation) {
        case '+':
            result = firstNumber + secondNumber;
            printf("%.2f + %.2f = %.2f\n", firstNumber, secondNumber, result);
            break;
        case '-':
            result = firstNumber - secondNumber;
            printf("%.2f - %.2f = %.2f\n", firstNumber, secondNumber, result);
            break;
        case '*':
            result = firstNumber * secondNumber;
            printf("%.2f * %.2f = %.2f\n", firstNumber, secondNumber, result);
            break;
        case '/':
            if (secondNumber == 0) {
                printf("Cannot divide by zero.\n");
                break;
            }
            result = firstNumber / secondNumber;
            printf("%.2f / %.2f = %.2f\n", firstNumber, secondNumber, result);
            break;
    }

    pauseForEnter();
}

static void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            board[row][col] = ' ';
        }
    }
}

static void displayBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf(" %c ", board[row][col]);
            if (col < BOARD_SIZE - 1) {
                printf("|");
            }
        }
        printf("\n");
        if (row < BOARD_SIZE - 1) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

static bool checkWin(char board[BOARD_SIZE][BOARD_SIZE], char player) {
    for (int i = 0; i < BOARD_SIZE; i++) {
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

static bool boardFull(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (board[row][col] == ' ') {
                return false;
            }
        }
    }

    return true;
}

static void runTicTacToe(void) {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer = 'X';
    int row;
    int col;

    clearScreen();
    initializeBoard(board);

    printf(ANSI_BOLD ANSI_GREEN "Tic-Tac-Toe" ANSI_RESET "\n");
    printf(ANSI_DIM "Enter row and column numbers from 1 to 3.\n" ANSI_RESET);

    while (true) {
        displayBoard(board);

        if (!readInt("Player row: ", &row)) {
            return;
        }

        if (!readInt("Player column: ", &col)) {
            return;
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
            return;
        }

        if (boardFull(board)) {
            displayBoard(board);
            printf("It's a draw!\n");
            return;
        }

        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    pauseForEnter();
}

static void runNumberGuessingGame(void) {
    int secretNumber;
    int guess;
    int attempts = 0;

    secretNumber = rand() % 100 + 1;

    clearScreen();
    printf(ANSI_BOLD ANSI_YELLOW "Number Guessing Game" ANSI_RESET "\n");
    printf(ANSI_DIM "I am thinking of a number between 1 and 100.\n" ANSI_RESET);

    while (1) {
        if (!readInt("Enter your guess: ", &guess)) {
            return;
        }

        attempts++;

        if (guess < secretNumber) {
            printf("Too low. Try again.\n");
        } else if (guess > secretNumber) {
            printf("Too high. Try again.\n");
        } else {
            printf("Correct! You guessed it in %d attempts.\n", attempts);
            break;
        }
    }

    pauseForEnter();
}

static void runDigitalClock(void) {
    time_t now;
    struct tm *currentTime;
    char buffer[64];

    clearScreen();
    printf(ANSI_BOLD ANSI_MAGENTA "Digital Clock" ANSI_RESET "\n");
    printf(ANSI_DIM "Showing the current time for 10 seconds so you can return to the menu.\n" ANSI_RESET);

    for (int i = 0; i < 10; i++) {
        time(&now);
        currentTime = localtime(&now);
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", currentTime);

        printf("\r%s", buffer);
        fflush(stdout);
        sleep(1);
    }

    printf("\n");
    pauseForEnter();
}

static void drawMenuFrame(void) {
    clear();
    attron(COLOR_PAIR(COLOR_TITLE));
    drawAsciiBanner();
    attroff(COLOR_PAIR(COLOR_TITLE));

    mvprintw(8, (COLS - 31) / 2, "C Beginner Project Picker");
    mvprintw(9, (COLS - 45) / 2, "Pick a project with the arrow keys and press Enter");
    int menu_w = MENU_WIDTH;
    int menu_h = 14;
    int startx = (COLS - menu_w) / 2;
    int starty = 11;
    drawBorder(starty, startx, menu_h, menu_w);
}

static void drawMenuOption(int y, int x, const char *label, const char *description, bool selected, int colorPair) {
    attron(COLOR_PAIR(colorPair));

    if (selected) {
        attron(A_REVERSE | A_BOLD);
    }

    mvprintw(y, x, "%-22s", label);
    mvprintw(y, x + 24, "%s", description);

    if (selected) {
        attroff(A_REVERSE | A_BOLD);
    }

    attroff(COLOR_PAIR(colorPair));
}

static void runPickerMenu(void) {
    const char *labels[] = {
        "1. Simple Calculator",
        "2. Tic-Tac-Toe",
        "3. Number Guessing Game",
        "4. Digital Clock",
        "0. Exit"
    };
    const char *descriptions[] = {
        "Basic operators and switch",
        "2D arrays and win logic",
        "rand() and comparisons",
        "time() and formatted output",
        "Close the picker"
    };
    const int colors[] = {
        COLOR_OPTION_ONE,
        COLOR_OPTION_TWO,
        COLOR_OPTION_THREE,
        COLOR_OPTION_FOUR,
        COLOR_HINT
    };

    int choice = 0;
    int key;
    int theme = 0; /* 0 = default, 1 = high-contrast */

    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);
    initColors(theme);

    while (1) {
        drawMenuFrame();

        int menu_w = MENU_WIDTH;
        int startx = (COLS - menu_w) / 2;
        int starty = 11;
        for (int i = 0; i < 5; i++) {
            drawMenuOption(starty + 2 + i * 2, startx + 4, labels[i], descriptions[i], choice == i, colors[i]);
        }

        mvhline(LINES - 4, 0, ACS_HLINE, COLS);
        mvprintw(LINES - 3, 2, "Selected: %s", descriptions[choice]);
        mvprintw(LINES - 2, 2, "Use arrow keys to move, Enter to select, q to quit, t to toggle theme.");
        refresh();

        key = getch();

        switch (key) {
            case KEY_UP:
                choice = (choice == 0) ? 4 : choice - 1;
                break;
            case KEY_DOWN:
                choice = (choice == 4) ? 0 : choice + 1;
                break;
            case 't':
            case 'T':
                theme = 1 - theme;
                initColors(theme);
                break;
            case 'q':
            case 'Q':
                endwin();
                return;
            case 10:
            case KEY_ENTER:
                endwin();

                switch (choice) {
                    case 0:
                        runCalculator();
                        break;
                    case 1:
                        runTicTacToe();
                        break;
                    case 2:
                        runNumberGuessingGame();
                        break;
                    case 3:
                        runDigitalClock();
                        break;
                    case 4:
                        return;
                }

                initscr();
                noecho();
                cbreak();
                keypad(stdscr, TRUE);
                curs_set(0);
                initColors(theme);
                break;
        }
    }
}

int main(void) {
    srand((unsigned int) time(NULL));

    runPickerMenu();

    endwin();
    clearScreen();
    printf(ANSI_BOLD "Goodbye!" ANSI_RESET "\n");

    return 0;
}