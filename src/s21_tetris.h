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

const static int WIDTH = 19;      // Ширина игрового поля
const static int HEIGHT = 15;     // Высота игрового поля
using namespace std;
const char symbols[][4] = {
    {' ', ' ', ' ', ' '},
    {' ', '*', '*', ' '},
    {' ', '*', '*', ' '},
    {' ', ' ', ' ', ' '}
};
const int rows = sizeof(symbols)/sizeof(symbols[0]);
const int cols = sizeof(symbols[0])/sizeof(char);

class s21_tetris {

char matrix[HEIGHT][WIDTH]; // Массив для хранения состояния игрового поля
int block_y = 1;            // Начальная позиция блока по Y
int block_x = WIDTH / 2;    // Начальная позиция блока по X
public:
    s21_tetris(){}
    ~s21_tetris(){}
void mov();
void initialize();
void moving(int ch);
void draw();
bool canMoveDown();
void dropBlock();
void run();
bool canMoveLeft();
bool canMoveRight();
//bool checkCollision(int newY, int newX);
};

#endif //CPP_TETRIS
