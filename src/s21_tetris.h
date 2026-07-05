#ifndef CPP_TETRIS
#define CPP_TETRIS

#include <cstdio>
#include <ncurses.h>
#include <system_error>
#include <unistd.h>
#include <cstdlib>
#include <ctime>
#include <ncurses.h>
#include <iostream>
#include <vector>
#include "s21_tetris_figur.h"

const static int WIDTH = 19;
const static int HEIGHT = 15;
using namespace std;

class s21_tetris {

char matrix[HEIGHT][WIDTH];
int block_y = 1;
int block_x = WIDTH / 2;
char currentFigure[4][4];
int figureType;
int figureRotation;
public:
    s21_tetris(){}
    ~s21_tetris(){}
void mov();
void initialize();
void moving(int ch);
void draw();
bool canMoveDown();
void dropBlock();
void spawnFigure();
void run();
bool canMoveLeft();
bool canMoveRight();
//bool checkCollision(int newY, int newX);
};

#endif //CPP_TETRIS
