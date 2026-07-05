#ifndef S21_TETRIS_FIGUR_H
#define S21_TETRIS_FIGUR_H

const int FIGURE_COUNT = 7;
extern const char figures[FIGURE_COUNT][4][4];

void initFigures();
int getRandomFigure();
void rotateFigure(const char src[4][4], char dst[4][4]);

#endif
