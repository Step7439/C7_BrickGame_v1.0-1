# Реализация фигур Тетриса

## Структура файлов

```
src/
├── s21_tetris.h          # Заголовок основного класса
├── s21_tetris.cpp         # Реализация игровой логики
├── s21_tetris_figur.h     # Заголовок фигур
├── s21_tetris_figur.cpp   # Реализация 7 тетрамино
├── main.cpp               # Точка входа
└── Makefile
```

---

## s21_tetris_figur.h

```cpp
#ifndef S21_TETRIS_FIGUR_H
#define S21_TETRIS_FIGUR_H

const int FIGURE_COUNT = 7;
extern const char figures[FIGURE_COUNT][4][4];

void initFigures();
int getRandomFigure();
void rotateFigure(const char src[4][4], char dst[4][4]);

#endif
```

---

## s21_tetris_figur.cpp

```cpp
#include "s21_tetris_figur.h"
#include <cstdlib>
#include <ctime>

const char figures[FIGURE_COUNT][4][4] = {
  // I
  {{' ', ' ', ' ', ' '},
   {'*', '*', '*', '*'},
   {' ', ' ', ' ', ' '},
   {' ', ' ', ' ', ' '}},
  // O
  {{' ', ' ', ' ', ' '},
   {' ', '*', '*', ' '},
   {' ', '*', '*', ' '},
   {' ', ' ', ' ', ' '}},
  // T
  {{' ', ' ', ' ', ' '},
   {' ', '*', '*', '*'},
   {' ', ' ', '*', ' '},
   {' ', ' ', ' ', ' '}},
  // S
  {{' ', ' ', ' ', ' '},
   {' ', '*', '*', ' '},
   {'*', '*', ' ', ' '},
   {' ', ' ', ' ', ' '}},
  // Z
  {{' ', ' ', ' ', ' '},
   {'*', '*', ' ', ' '},
   {' ', '*', '*', ' '},
   {' ', ' ', ' ', ' '}},
  // L
  {{' ', ' ', ' ', ' '},
   {'*', ' ', ' ', ' '},
   {'*', '*', '*', ' '},
   {' ', ' ', ' ', ' '}},
  // J
  {{' ', ' ', ' ', ' '},
   {' ', ' ', '*', ' '},
   {'*', '*', '*', ' '},
   {' ', ' ', ' ', ' '}}
};

void initFigures() {
  srand(time(NULL));
}

int getRandomFigure() {
  return rand() % FIGURE_COUNT;
}

void rotateFigure(const char src[4][4], char dst[4][4]) {
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      dst[x][3 - y] = src[y][x];
    }
  }
}
```

---

## s21_tetris.h (изменения)

```cpp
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
};
```

---

## s21_tetris.cpp (изменения)

### canMoveLeft / canMoveRight / canMoveDown

Заменены `symbols` на `currentFigure`, `rows`/`cols` на `4`:

```cpp
bool s21_tetris::canMoveLeft() {
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            if (currentFigure[row][col] != ' ') {
                if (block_x + col - 1 < 0 || matrix[block_y + row][block_x + col - 1] != ' ')
                    return false;
            }
        }
    }
    return true;
}

bool s21_tetris::canMoveRight() {
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            if (currentFigure[row][col] != ' ') {
                if (block_x + col + 1 >= WIDTH || matrix[block_y + row][block_x + col + 1] != ' ')
                    return false;
            }
        }
    }
    return true;
}

bool s21_tetris::canMoveDown() {
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            if (currentFigure[row][col] != ' ') {
                if ((block_y + row + 1 >= HEIGHT) ||
                    (matrix[block_y + row + 1][block_x + col] != ' ')) {
                    return false;
                }
            }
        }
    }
    return true;
}
```

### draw

```cpp
void s21_tetris::draw() {
    clear();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            mvaddch(y, x, matrix[y][x]);
        }
    }
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            mvaddch(block_y + row, block_x + col, currentFigure[row][col]);
        }
    }
    refresh();
}
```

### dropBlock

```cpp
void s21_tetris::dropBlock() {
        if (canMoveDown()) {
             for (int row = 0; row < 4; row++) {
                for (int col = 0; col < 4; col++) {
                    matrix[block_y + row][block_x + col] = ' ';
                }
            }
             block_y++;
            for (int row = 0; row < 4; row++) {
               for (int col = 0; col < 4; col++) {
                   matrix[block_y + row][block_x + col] = currentFigure[row][col];
               }
           }
        }
        else {
                for (int row = 0; row < 4; row++) {
                    for (int col = 0; col < 4; col++) {
                        matrix[block_y + row][block_x + col] = currentFigure[row][col];
                    }
                }
                spawnFigure();
            }
}
```

### spawnFigure (новая функция)

```cpp
void s21_tetris::spawnFigure() {
    block_y = 1;
    block_x = WIDTH / 2;
    figureType = getRandomFigure();
    figureRotation = 0;
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            currentFigure[y][x] = figures[figureType][y][x];
        }
    }
}
```

---

## main.cpp (изменения)

```cpp
int main() {
    s21_tetris tetris;
    tetris.run();
    initFigures();
    tetris.spawnFigure();
    // ... остальной код цикла
}
```

---

## Визуализация 7 фигур

```
I:          O:          T:          S:          Z:          L:          J:

    *         * *         * * *       * *         * *         *           *
    *         * *           *           * *           * *       * * *       * * *
    *
    *
```

---

## Компиляция

```bash
cd src
make
```

**Зависимость:** нужен `libncurses-dev`:
```bash
sudo apt-get install libncurses-dev
```
