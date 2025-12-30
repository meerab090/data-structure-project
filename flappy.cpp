#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>

#define WIN_WIDTH 70
#define SCREEN_WIDTH 90
#define SCREEN_HEIGHT 26
#define GAP_SIZE 7

using namespace std;

HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
COORD CursorPosition;

int birdPos, score, pipePos[2], gapPos[2];
bool pipeFlag[2];
char bird[2][6] = { {'/', '-', '-', 'o', '\\', ' '}, {'|', '_', '_', '_', ' ', '>'} };

void setCursorVisibility(bool visible);
void gotoxy(int x, int y);
void drawBird();
void eraseBird();
void drawPipe(int ind);
void erasePipe(int ind);
void genPipe(int ind);
void updateScore();
bool collision();
void gameover();
void instructions();
void setup();
void play();
void mainMenu();

int main() {
    srand(time(0));
    setCursorVisibility(false);
    mainMenu();
    return 0;
}

void mainMenu() {
    while (true) {
        system("cls");
        gotoxy(10, 5); cout << " -------------------------- ";
        gotoxy(10, 6); cout << " |      Flappy Bird       | ";
        gotoxy(10, 7); cout << " --------------------------";
        gotoxy(10, 9); cout << "1. Start Game";
        gotoxy(10, 10); cout << "2. Instructions";
        gotoxy(10, 11); cout << "3. Quit";
        gotoxy(10, 13); cout << "Select option: ";

        char op = _getch();
        if (op == '1') play();
        else if (op == '2') instructions();
        else if (op == '3') exit(0);
    }
}

void setup() {
    birdPos = 6; score = 0;
    pipePos[0] = pipePos[1] = 4;
    pipeFlag[0] = true; pipeFlag[1] = false;
    genPipe(0); genPipe(1);
}

void play() {
    setup();
    while (true) {
        if (_kbhit() && _getch() == ' ') birdPos -= 3; // Bird jump on space
        drawBird(); drawPipe(0); drawPipe(1);

        if (collision()) { gameover(); return; }
        Sleep(100);
        
        eraseBird(); erasePipe(0); erasePipe(1); birdPos++; pipePos[0]++;
        
        if (pipePos[0] > 68) { score++; pipePos[0] = 4; genPipe(0); }
    }
}

void instructions() {
    system("cls");
    cout << "Instructions:\n";
    cout << "----------------\n";
    cout << "Press the spacebar to make the bird fly.\n";
    cout << "Avoid hitting the pipes to score points.\n";
    cout << "Press any key to return to the main menu...";
    _getch();
}

void drawBird() {
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 6; j++)
            gotoxy(2 + j, birdPos + i), cout << bird[i][j];
}

void eraseBird() {
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 6; j++)
            gotoxy(2 + j, birdPos + i), cout << " ";
}

void drawPipe(int ind) {
    for (int i = 0; i < gapPos[ind]; i++) gotoxy(WIN_WIDTH - pipePos[ind], i + 1), cout << "***";
    for (int i = gapPos[ind] + GAP_SIZE; i < SCREEN_HEIGHT - 1; i++) gotoxy(WIN_WIDTH - pipePos[ind], i + 1), cout << "***";
}

void erasePipe(int ind) {
    for (int i = 0; i < gapPos[ind]; i++) gotoxy(WIN_WIDTH - pipePos[ind], i + 1), cout << "   ";
    for (int i = gapPos[ind] + GAP_SIZE; i < SCREEN_HEIGHT - 1; i++) gotoxy(WIN_WIDTH - pipePos[ind], i + 1), cout << "   ";
}

void genPipe(int ind) { gapPos[ind] = 3 + rand() % (SCREEN_HEIGHT - GAP_SIZE - 3); }

void updateScore() { gotoxy(WIN_WIDTH + 7, 5); cout << "Score: " << score; }

bool collision() { return pipePos[0] >= 61 && (birdPos < gapPos[0] || birdPos > gapPos[0] + GAP_SIZE); }

void gameover() {
    system("cls");
    cout << "\n\n\tGame Over! Score: " << score << "\n\tPress any key to go back to menu.\n";
    _getch();
}

void setCursorVisibility(bool visible) {
    CONSOLE_CURSOR_INFO info;
    info.bVisible = visible; info.dwSize = 20;
    SetConsoleCursorInfo(console, &info);
}

void gotoxy(int x, int y) { CursorPosition.X = x; CursorPosition.Y = y; SetConsoleCursorPosition(console, CursorPosition); }

