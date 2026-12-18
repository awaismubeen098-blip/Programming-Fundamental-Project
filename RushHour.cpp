#include "util.h"  // Libraries
#include <iostream>
#include <cstdio>
#include <cstdlib>
using namespace std;
const int BOARD    = 20; // Constants
const int CELL     = 40;
const int WIN_W    = 1020;
const int WIN_H    = 840;
const int PANEL_X  = BOARD * CELL;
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
extern float pal[26][3]; //Global variables also in awais file 
extern int state, menuSel;
extern int** grid;
extern int *carR, *carC, *carDir, *carCol, *carFlag;
extern int carCount;
extern int *obsR, *obsC, *obsType;
extern int obsCount;
extern int *pasR, *pasC, *pasDR, *pasDC;
extern int pasCount;
extern int taxiR, taxiC, taxiType, carrying, destR, destC, score, delivered;
extern char playerName[];
extern int nameLen;
extern int hsScore[5];
extern char hsName[5][20];
extern int hsCount;
extern int heldDir, tapDir, autoMode, paused, gameMs, lastRealMs;
extern int lastTaxiMs, lastCarMs, carDelay, resultWin;
extern char msg[64];
extern int msgEnd;
int strLen(const char* s); // functions prototypes declared in awais part 
void copyStr(char* dst, const char* src);
int rnd(int n);
void setMsg(const char* s);
void setMsgNum(const char* s, int pts);
int inside(int r, int c);
int isRoad(int r, int c);
int manhattan(int r1, int c1, int r2, int c2);
int carAt(int r, int c);
int obsAt(int r, int c);
int pasAt(int r, int c);
int cellFree(int r, int c);
void freeGame();
int countReachable();
int countRoads();
int isProtected(int r, int c);
void generateBoard();
void placeObstacles();
int addCar();
int isSomeonesDestination(int r, int c);
int spawnPassenger();
void removePassenger(int idx);
void refillPassengers();
void newGame();
void loadHighScores();
void saveHighScores();
void addHighScore(int s, const char* name);
void endGame();
int carCanGo(int i, int d);
void resetOvertakeFlags();
void moveCars();
