#include "util.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
using namespace std;

const int BOARD    = 20;
const int CELL     = 40;
const int WIN_W    = 1020;
const int WIN_H    = 840;
const int PANEL_X  = BOARD * CELL;
const int MAXCARS  = 14;
const int MAXPAS   = 5;
const int NUMOBS   = 8;
const int GAME_MS  = 180000;
const int WIN_SCORE = 100;
const int NAMELEN  = 15;

const int ST_MENU   = 0;
const int ST_COLOR  = 1;
const int ST_NAME   = 2;
const int ST_PLAY   = 3;
const int ST_OVER   = 4;
const int ST_SCORES = 5;

const int dR[4] = { -1, 0, 1, 0 };
const int dC[4] = {  0, 1, 0, -1 };

const int K_WHITE = 0, K_BLACK = 1, K_RED = 2, K_YELLOW = 3, K_GOLD = 4,
          K_GREEN = 5, K_LIME = 6, K_DKGREEN = 7, K_FOREST = 8, K_SKY = 9,
          K_STEEL = 10, K_NAVY = 11, K_DIM = 12, K_GRAY = 13, K_LTGRAY = 14,
          K_GAINS = 15, K_ORANGE = 16, K_TOMATO = 17, K_BROWN = 18, K_PERU = 19,
          K_DKRED = 20, K_BLUE = 21, K_LIMECAR = 22, K_PURPLE = 23,
          K_TEAL = 24, K_SLATE = 25;

float pal[26][3] = {
    { 1.00f, 1.00f, 1.00f }, { 0.00f, 0.00f, 0.00f }, { 0.90f, 0.05f, 0.05f },
    { 1.00f, 0.85f, 0.00f }, { 1.00f, 0.80f, 0.20f }, { 0.05f, 0.65f, 0.15f },
    { 0.45f, 1.00f, 0.35f }, { 0.00f, 0.40f, 0.10f }, { 0.10f, 0.50f, 0.10f },
    { 0.55f, 0.80f, 1.00f }, { 0.25f, 0.45f, 0.70f }, { 0.04f, 0.08f, 0.25f },
    { 0.30f, 0.30f, 0.30f }, { 0.50f, 0.50f, 0.50f }, { 0.80f, 0.80f, 0.80f },
    { 0.82f, 0.82f, 0.82f }, { 1.00f, 0.55f, 0.00f }, { 1.00f, 0.40f, 0.30f },
    { 0.50f, 0.27f, 0.08f }, { 0.85f, 0.55f, 0.25f }, { 0.55f, 0.00f, 0.00f },
    { 0.15f, 0.35f, 0.90f }, { 0.55f, 0.80f, 0.15f }, { 0.55f, 0.20f, 0.80f },
    { 0.00f, 0.65f, 0.65f }, { 0.40f, 0.40f, 0.85f }
};

const int CAR_PALETTE[6] = { K_BLUE, K_LIMECAR, K_PURPLE, K_TEAL, K_SLATE, K_DKGREEN };

int state = ST_MENU, menuSel = 0;
int** grid = 0;
int* carR = 0; int* carC = 0; int* carDir = 0; int* carCol = 0; int* carFlag = 0; int carCount = 0;
int* obsR = 0; int* obsC = 0; int* obsType = 0; int obsCount = 0;
int* pasR = 0; int* pasC = 0; int* pasDR = 0; int* pasDC = 0; int pasCount = 0;
int taxiR = 0, taxiC = 0, taxiType = 0, carrying = 0, destR = 0, destC = 0, score = 0, delivered = 0;
char playerName[NAMELEN + 1] = ""; int nameLen = 0;
int hsScore[5]; char hsName[5][20]; int hsCount = 0;
int heldDir = -1, tapDir = -1, autoMode = 0, paused = 0, gameMs = 0, lastRealMs = 0, lastTaxiMs = 0, lastCarMs = 0, carDelay = 450, resultWin = 0;
char msg[64] = ""; int msgEnd = 0;

// Returns the length of a C string using pointer traversal.
int strLen(const char* s) {
    int n = 0;
    while (*s) {
        n++;
        s++;
    }
    return n;
}

// Copies src into dst and null-terminates it.
void copyStr(char* dst, const char* src) {
    while (*src) {
        *dst = *src;
        dst++;
        src++;
    }
    *dst = 0;
}

// Returns a random integer in [0, n - 1].
int rnd(int n) {
    if (n <= 1) return 0;
    return (int)GetRandInRange(0, n);
}

// Sets a temporary HUD message shown for 2.2 seconds.
void setMsg(const char* s) {
    copyStr(msg, s);
    msgEnd = gameMs + 2200;
}

// Sets a temporary HUD message with a numeric value.
void setMsgNum(const char* s, int pts) {
    snprintf(msg, sizeof(msg), "%s %d", s, pts);
    msgEnd = gameMs + 2200;
}

// Checks whether (r, c) is inside the board.
int inside(int r, int c) {
    return (r >= 0 && r < BOARD && c >= 0 && c < BOARD);
}

// Checks whether (r, c) is an in-bounds road cell.
int isRoad(int r, int c) {
    return (inside(r, c) && grid[r][c] == 0);
}

// Computes Manhattan distance between two cells.
int manhattan(int r1, int c1, int r2, int c2) {
    int a = r1 - r2, b = c1 - c2;
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    return a + b;
}

// Finds the traffic car index at (r, c), or -1.
int carAt(int r, int c) {
    for (int i = 0; i < carCount; i++) {
        if (carR[i] == r && carC[i] == c) return i;
    }
    return -1;
}

// Finds the obstacle index at (r, c), or -1.
int obsAt(int r, int c) {
    for (int i = 0; i < obsCount; i++) {
        if (obsR[i] == r && obsC[i] == c) return i;
    }
    return -1;
}

// Finds the waiting passenger index at (r, c), or -1.
int pasAt(int r, int c) {
    for (int i = 0; i < pasCount; i++) {
        if (pasR[i] == r && pasC[i] == c) return i;
    }
    return -1;
}

// Returns 1 if (r, c) is a completely unoccupied road cell.
int cellFree(int r, int c) {
    if (!isRoad(r, c)) return 0;
    if (carAt(r, c) >= 0 || obsAt(r, c) >= 0 || pasAt(r, c) >= 0) return 0;
    if (r == taxiR && c == taxiC) return 0;
    return 1;
}
