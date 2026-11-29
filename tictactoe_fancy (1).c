/*
 * TIC-TAC-TOE - Two Player Console Game (C)  --  Colour + Animation edition
 * Concepts: 2D arrays, functions, loops, conditional statements
 *
 * Still a pure console program (no external libraries), but uses ANSI colours,
 * box-drawing characters and small animations to look like a real game.
 *
 * Compile:  gcc tictactoe_fancy.c -o tictactoe_fancy
 * Run    :  .\tictactoe_fancy      (Windows)   ./tictactoe_fancy   (Linux/Mac)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#define SIZE     3
#define NAME_LEN 16

/* Result codes */
#define WIN  1
#define DRAW 2

/* ANSI colours / styles */
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define REV     "\033[7m"
#define GRAY    "\033[90m"
#define RED     "\033[91m"
#define GREEN   "\033[92m"
#define YELLOW  "\033[93m"
#define BLUE    "\033[94m"
#define MAGENTA "\033[95m"
#define CYAN    "\033[96m"
#define X_STYLE "\033[1;91m"   /* bold red  */
#define O_STYLE "\033[1;96m"   /* bold cyan */

/* ---------- Prototypes ---------- */
void initTerminal(void);
void msleep(int ms);
void clearScreen(void);
void hideCursor(void);
void showCursor(void);
void typeText(const char *text, int delayMs);
void showSplash(void);
void showMenu(const char names[2][NAME_LEN], const int scores[3]);
void showInstructions(void);
void showScores(const char names[2][NAME_LEN], const int scores[3]);
void askNames(char names[2][NAME_LEN]);
int  getMenuChoice(void);
int  getCellNumber(const char *name, char player);
void waitForEnter(void);

void initBoard(char board[SIZE][SIZE]);
void printCell(char board[SIZE][SIZE], int idx, const int hl[3], int hlOn);
void drawGame(char board[SIZE][SIZE], const char names[2][NAME_LEN],
              char current, int moves, const int hl[3], int hlOn);
int  isValidMove(char board[SIZE][SIZE], int cell);
void makeMove(char board[SIZE][SIZE], int cell, char player);
int  checkWin(char board[SIZE][SIZE], char player, int line[3]);
int  isBoardFull(char board[SIZE][SIZE]);
void flashCell(char board[SIZE][SIZE], const char names[2][NAME_LEN],
               char current, int moves, int cell);
void celebrate(void);
int  playGame(char board[SIZE][SIZE], const char names[2][NAME_LEN], char *winner);

/* ================================================================== */
/*  MAIN                                                              */
/* ================================================================== */
int main(void)
{
    char board[SIZE][SIZE];
    char names[2][NAME_LEN] = { "Player 1", "Player 2" };
    int  scores[3] = { 0, 0, 0 };          /* X wins, O wins, draws */
    int  choice;
    char winner;

    srand((unsigned)time(NULL));
    initTerminal();
    showSplash();
    askNames(names);

    do {
        showMenu(names, scores);
        choice = getMenuChoice();

        switch (choice) {
        case 1:
            if (playGame(board, names, &winner) == WIN) {
                if (winner == 'X') scores[0]++;
                else               scores[1]++;
            } else {
                scores[2]++;
            }
            waitForEnter();
            break;
        case 2:
            showInstructions();
            waitForEnter();
            break;
        case 3:
            showScores(names, scores);
            waitForEnter();
            break;
        case 4:
            askNames(names);
            break;
        case 5:
            scores[0] = scores[1] = scores[2] = 0;
            printf("\n  %sScores have been reset.%s\n", YELLOW, RESET);
            waitForEnter();
            break;
        case 6:
            clearScreen();
            showScores(names, scores);
            printf("\n  ");
            typeText("Thanks for playing! See you next time.", 25);
            printf("\n\n");
            break;
        default:
            printf("\n  %sInvalid choice! Enter a number from 1 to 6.%s\n", RED, RESET);
            waitForEnter();
        }
    } while (choice != 6);

    showCursor();
    return 0;
}

/* ================================================================== */
/*  TERMINAL HELPERS                                                  */
/* ================================================================== */
void initTerminal(void)
{
#ifdef _WIN32
    #ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
    #define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
    #endif
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    SetConsoleOutputCP(CP_UTF8);                       /* box-drawing chars */
    if (GetConsoleMode(h, &mode))
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
}

void msleep(int ms)
{
    fflush(stdout);
#ifdef _WIN32
    Sleep(ms);
#else
    usleep(ms * 1000);
#endif
}

void clearScreen(void)  { printf("\033[2J\033[H"); }
void hideCursor(void)   { printf("\033[?25l"); }
void showCursor(void)   { printf("\033[?25h"); }

void typeText(const char *text, int delayMs)
{
    int i;
    for (i = 0; text[i] != '\0'; i++) {
        putchar(text[i]);
        msleep(delayMs);
    }
}

void waitForEnter(void)
{
    char line[64];
    printf("\n  %sPress Enter to continue...%s", GRAY, RESET);
    if (fgets(line, sizeof(line), stdin) == NULL) return;
}

/* ================================================================== */
/*  SPLASH SCREEN & MENUS                                             */
/* ================================================================== */
void showSplash(void)
{
    const char *logo[3] = {
        "  \xE2\x95\x94\xE2\x95\xA6\xE2\x95\x97\xE2\x95\xA6\xE2\x95\x94\xE2\x95\x90\xE2\x95\x97  \xE2\x95\x94\xE2\x95\xA6\xE2\x95\x97\xE2\x95\x94\xE2\x95\x90\xE2\x95\x97\xE2\x95\x94\xE2\x95\x90\xE2\x95\x97  \xE2\x95\x94\xE2\x95\xA6\xE2\x95\x97\xE2\x95\x94\xE2\x95\x90\xE2\x95\x97\xE2\x95\x94\xE2\x95\x90\xE2\x95\x97",
        "   \xE2\x95\x91 \xE2\x95\x91\xE2\x95\x91     \xE2\x95\x91 \xE2\x95\xA0\xE2\x95\x90\xE2\x95\xA3\xE2\x95\x91     \xE2\x95\x91 \xE2\x95\x91 \xE2\x95\x91\xE2\x95\xA3 ",
        "   \xE2\x95\xA9 \xE2\x95\xA9\xE2\x95\x9A\xE2\x95\x90\xE2\x95\x9D  \xE2\x95\xA9 \xE2\x95\xA9 \xE2\x95\xA9\xE2\x95\x9A\xE2\x95\x90\xE2\x95\x9D  \xE2\x95\xA9 \xE2\x95\x9A\xE2\x95\x90\xE2\x95\x9D\xE2\x95\x9A\xE2\x95\x90\xE2\x95\x9D"
    };
    const char *colors[3] = { RED, YELLOW, CYAN };
    int i;

    hideCursor();
    clearScreen();
    printf("\n\n");
    for (i = 0; i < 3; i++) {
        printf("%s%s%s\n", BOLD, colors[i], logo[i]);
        msleep(300);
    }
    printf("%s\n", RESET);
    printf("        %s~ A Two Player Game ~%s\n\n", GRAY, RESET);
    msleep(400);

    printf("  Loading ");
    for (i = 0; i < 24; i++) {
        printf("%s\xE2\x96\x88%s", GREEN, RESET);
        msleep(45);
    }
    printf(" %sReady!%s\n", GREEN, RESET);
    msleep(500);
    showCursor();
}

void showMenu(const char names[2][NAME_LEN], const int scores[3])
{
    clearScreen();
    printf("\n");
    printf("  %s\xE2\x95\xAD\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x95\xAE%s\n", YELLOW, RESET);
    printf("  %s\xE2\x94\x82%s    %s%sT I C  -  T A C  -  T O E%s     %s\xE2\x94\x82%s\n",
           YELLOW, RESET, BOLD, CYAN, RESET, YELLOW, RESET);
    printf("  %s\xE2\x94\x9C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\xA4%s\n", YELLOW, RESET);
    printf("  %s\xE2\x94\x82%s  %s1%s  Start New Game               %s\xE2\x94\x82%s\n", YELLOW, RESET, GREEN, RESET, YELLOW, RESET);
    printf("  %s\xE2\x94\x82%s  %s2%s  How to Play                  %s\xE2\x94\x82%s\n", YELLOW, RESET, GREEN, RESET, YELLOW, RESET);
    printf("  %s\xE2\x94\x82%s  %s3%s  Scoreboard                   %s\xE2\x94\x82%s\n", YELLOW, RESET, GREEN, RESET, YELLOW, RESET);
    printf("  %s\xE2\x94\x82%s  %s4%s  Change Player Names          %s\xE2\x94\x82%s\n", YELLOW, RESET, GREEN, RESET, YELLOW, RESET);
    printf("  %s\xE2\x94\x82%s  %s5%s  Reset Scores                 %s\xE2\x94\x82%s\n", YELLOW, RESET, GREEN, RESET, YELLOW, RESET);
    printf("  %s\xE2\x94\x82%s  %s6%s  Exit                         %s\xE2\x94\x82%s\n", YELLOW, RESET, GREEN, RESET, YELLOW, RESET);
    printf("  %s\xE2\x95\xB0\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x95\xAF%s\n", YELLOW, RESET);
    printf("   %sX%s %s: %d    %sO%s %s: %d    %sDraws: %d%s\n",
           X_STYLE, RESET, names[0], scores[0],
           O_STYLE, RESET, names[1], scores[1],
           GRAY, scores[2], RESET);
    printf("\n  Enter your choice (1-6): ");
}

void showInstructions(void)
{
    clearScreen();
    printf("\n  %s%s=========== HOW TO PLAY ===========%s\n\n", BOLD, CYAN, RESET);
    printf("  1. The game is played on a 3x3 board.\n");
    printf("  2. %sX%s goes first, then %sO%s.\n", X_STYLE, RESET, O_STYLE, RESET);
    printf("  3. On your turn, type the number (1-9) of an empty cell:\n\n");
    printf("            %s1 | 2 | 3%s\n", GRAY, RESET);
    printf("            %s---+---+---%s\n", GRAY, RESET);
    printf("            %s4 | 5 | 6%s\n", GRAY, RESET);
    printf("            %s---+---+---%s\n", GRAY, RESET);
    printf("            %s7 | 8 | 9%s\n\n", GRAY, RESET);
    printf("  4. Get 3 of your marks in a row, column or diagonal to %swin%s.\n", GREEN, RESET);
    printf("  5. If all 9 cells fill up with no winner, it's a %sdraw%s.\n", YELLOW, RESET);
}

void showScores(const char names[2][NAME_LEN], const int scores[3])
{
    int i;
    printf("\n  %s%s--------- SCOREBOARD ---------%s\n\n", BOLD, CYAN, RESET);

    printf("  %s%-*s%s %2d  %s", X_STYLE, NAME_LEN, names[0], RESET, scores[0], RED);
    for (i = 0; i < scores[0] && i < 20; i++) printf("\xE2\x96\x88");
    printf("%s\n", RESET);

    printf("  %s%-*s%s %2d  %s", O_STYLE, NAME_LEN, names[1], RESET, scores[1], CYAN);
    for (i = 0; i < scores[1] && i < 20; i++) printf("\xE2\x96\x88");
    printf("%s\n", RESET);

    printf("  %s%-*s %2d  ", GRAY, NAME_LEN, "Draws", scores[2]);
    for (i = 0; i < scores[2] && i < 20; i++) printf("\xE2\x96\x88");
    printf("%s\n", RESET);

    printf("\n  Games played: %d\n", scores[0] + scores[1] + scores[2]);
}

void askNames(char names[2][NAME_LEN])
{
    char line[64];
    int i;
    char mark[2] = { 'X', 'O' };

    clearScreen();
    printf("\n  %s%sPLAYER SETUP%s  %s(press Enter to keep the default)%s\n\n",
           BOLD, CYAN, RESET, GRAY, RESET);

    for (i = 0; i < 2; i++) {
        printf("  Name for %s%c%s [%s]: ", i == 0 ? X_STYLE : O_STYLE, mark[i], RESET, names[i]);
        if (fgets(line, sizeof(line), stdin) == NULL) return;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] != '\0') {
            strncpy(names[i], line, NAME_LEN - 1);
            names[i][NAME_LEN - 1] = '\0';
        }
    }
}

/* ================================================================== */
/*  INPUT                                                             */
/* ================================================================== */
int getMenuChoice(void)
{
    char line[64];
    int value;
    char extra;

    if (fgets(line, sizeof(line), stdin) == NULL)
        return 6;                                  /* EOF: exit */
    if (sscanf(line, "%d %c", &value, &extra) != 1)
        return -1;
    return value;
}

int getCellNumber(const char *name, char player)
{
    char line[64];
    int value;
    char extra;

    while (1) {
        printf("  %s%c%s %s, choose a cell (1-9): ",
               player == 'X' ? X_STYLE : O_STYLE, player, RESET, name);
        if (fgets(line, sizeof(line), stdin) == NULL)
            return -1;
        if (sscanf(line, "%d %c", &value, &extra) != 1) {
            printf("  %sInvalid input! Please enter a number only.%s\n", RED, RESET);
            continue;
        }
        if (value < 1 || value > 9) {
            printf("  %sOut of range! Choose between 1 and 9.%s\n", RED, RESET);
            continue;
        }
        return value;
    }
}

/* ================================================================== */
/*  BOARD LOGIC                                                       */
/* ================================================================== */
void initBoard(char board[SIZE][SIZE])
{
    int i, j;
    for (i = 0; i < SIZE; i++)
        for (j = 0; j < SIZE; j++)
            board[i][j] = ' ';
}

int isValidMove(char board[SIZE][SIZE], int cell)
{
    return board[(cell - 1) / SIZE][(cell - 1) % SIZE] == ' ';
}

void makeMove(char board[SIZE][SIZE], int cell, char player)
{
    board[(cell - 1) / SIZE][(cell - 1) % SIZE] = player;
}

/* Fills line[] with the 3 winning cell indexes (0-8) if player has won */
int checkWin(char board[SIZE][SIZE], char p, int line[3])
{
    int i;
    for (i = 0; i < SIZE; i++) {
        if (board[i][0] == p && board[i][1] == p && board[i][2] == p) {
            line[0] = i * 3; line[1] = i * 3 + 1; line[2] = i * 3 + 2;
            return 1;
        }
        if (board[0][i] == p && board[1][i] == p && board[2][i] == p) {
            line[0] = i; line[1] = i + 3; line[2] = i + 6;
            return 1;
        }
    }
    if (board[0][0] == p && board[1][1] == p && board[2][2] == p) {
        line[0] = 0; line[1] = 4; line[2] = 8;
        return 1;
    }
    if (board[0][2] == p && board[1][1] == p && board[2][0] == p) {
        line[0] = 2; line[1] = 4; line[2] = 6;
        return 1;
    }
    return 0;
}

int isBoardFull(char board[SIZE][SIZE])
{
    int i, j;
    for (i = 0; i < SIZE; i++)
        for (j = 0; j < SIZE; j++)
            if (board[i][j] == ' ')
                return 0;
    return 1;
}

/* ================================================================== */
/*  DRAWING & ANIMATION                                               */
/* ================================================================== */
void printCell(char board[SIZE][SIZE], int idx, const int hl[3], int hlOn)
{
    char c = board[idx / SIZE][idx % SIZE];
    int highlighted = hl != NULL && hlOn &&
                      (hl[0] == idx || hl[1] == idx || hl[2] == idx);

    if (c == ' ')
        printf(" %s%d%s ", GRAY, idx + 1, RESET);
    else if (highlighted)
        printf("%s%s %c %s", REV, c == 'X' ? X_STYLE : O_STYLE, c, RESET);
    else
        printf(" %s%c%s ", c == 'X' ? X_STYLE : O_STYLE, c, RESET);
}

void drawGame(char board[SIZE][SIZE], const char names[2][NAME_LEN],
              char current, int moves, const int hl[3], int hlOn)
{
    int r, c;

    clearScreen();
    printf("\n  %s%sT I C  -  T A C  -  T O E%s\n", BOLD, YELLOW, RESET);
    printf("  %s\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90%s\n\n", GRAY, RESET);

    printf("   %s %sX%s  %-*s\n", current == 'X' ? "\xE2\x96\xB6" : " ",
           X_STYLE, RESET, NAME_LEN, names[0]);
    printf("   %s %sO%s  %-*s\n\n", current == 'O' ? "\xE2\x96\xB6" : " ",
           O_STYLE, RESET, NAME_LEN, names[1]);

    printf("        %s\xE2\x94\x8C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x90%s\n", GRAY, RESET);
    for (r = 0; r < SIZE; r++) {
        printf("        %s\xE2\x94\x82%s", GRAY, RESET);
        for (c = 0; c < SIZE; c++) {
            printCell(board, r * SIZE + c, hl, hlOn);
            printf("%s\xE2\x94\x82%s", GRAY, RESET);
        }
        printf("\n");
        if (r < SIZE - 1)
            printf("        %s\xE2\x94\x9C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\xBC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\xBC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\xA4%s\n", GRAY, RESET);
    }
    printf("        %s\xE2\x94\x94\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x98%s\n\n", GRAY, RESET);
    printf("   %sMoves played: %d%s\n\n", GRAY, moves, RESET);
}

/* Blink the cell that was just played */
void flashCell(char board[SIZE][SIZE], const char names[2][NAME_LEN],
               char current, int moves, int cell)
{
    int hl[3] = { cell - 1, -1, -1 };
    int i;

    hideCursor();
    for (i = 0; i < 4; i++) {
        drawGame(board, names, current, moves, hl, i % 2 == 0);
        msleep(90);
    }
    showCursor();
}

/* Little confetti animation for the winner */
void celebrate(void)
{
    const char *cols[6]  = { RED, GREEN, YELLOW, BLUE, MAGENTA, CYAN };
    const char *chars[4] = { "*", "+", "o", "x" };
    int f, k;

    hideCursor();
    for (f = 0; f < 14; f++) {
        printf("\r   ");
        for (k = 0; k < 28; k++)
            printf("%s%s%s", cols[rand() % 6], chars[rand() % 4], RESET);
        msleep(90);
    }
    printf("\n");
    showCursor();
}

/* ================================================================== */
/*  GAME LOOP                                                         */
/* ================================================================== */
/* Returns WIN or DRAW; sets *winner ('X' or 'O') when WIN */
int playGame(char board[SIZE][SIZE], const char names[2][NAME_LEN], char *winner)
{
    char current = 'X';
    int  cell, moves = 0, i;
    int  line[3] = { -1, -1, -1 };
    char msg[64];

    initBoard(board);
    *winner = ' ';

    while (1) {
        drawGame(board, names, current, moves, NULL, 0);

        /* read a valid, unoccupied cell */
        while (1) {
            cell = getCellNumber(names[current == 'X' ? 0 : 1], current);
            if (cell == -1)
                return DRAW;                       /* input closed */
            if (isValidMove(board, cell))
                break;
            printf("  %sCell %d is already taken! Try another one.%s\n", RED, cell, RESET);
        }

        makeMove(board, cell, current);
        moves++;
        flashCell(board, names, current, moves, cell);

        if (checkWin(board, current, line)) {
            hideCursor();
            for (i = 0; i < 8; i++) {              /* blink winning line */
                drawGame(board, names, current, moves, line, i % 2 == 0);
                msleep(200);
            }
            drawGame(board, names, current, moves, line, 1);
            celebrate();
            snprintf(msg, sizeof(msg), "%s (%c) WINS THE GAME!",
                     names[current == 'X' ? 0 : 1], current);
            printf("\n   %s%s", BOLD, GREEN);
            typeText(msg, 35);
            printf("%s\n", RESET);
            showCursor();
            *winner = current;
            return WIN;
        }

        if (isBoardFull(board)) {
            drawGame(board, names, current, moves, NULL, 0);
            printf("   %s%s", BOLD, YELLOW);
            typeText("It's a DRAW! Nobody wins this time.", 30);
            printf("%s\n", RESET);
            return DRAW;
        }

        current = (current == 'X') ? 'O' : 'X';    /* switch player */
    }
}
