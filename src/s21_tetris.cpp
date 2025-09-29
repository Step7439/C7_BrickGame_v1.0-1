#include "s21_tetris.h"
//#include "s21_tetris_figur.cpp"
#include <ncurses.h>

void s21_tetris::initialize() {
    // Инициализация игрового поля
    for (int y = 0; y < HEIGHT ; y++) {
        for (int x = 0; x < WIDTH; x++) {
           char cell = (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) ? '#' : ' ';
                matrix[y][x] = cell;
                mvaddch(y, x, cell);
        }
    }
}

void s21_tetris::moving(int ch){
    if(ch == KEY_UP && canMoveDown() && matrix[block_y - 1][block_x] != '#') {
        matrix[block_y][block_x] = ' ';
        block_y--;}
    else if(ch == KEY_DOWN && canMoveDown() && matrix[block_y + 1][block_x] != '#') {
        matrix[block_y][block_x] = ' ';
        block_y++;}
    else if (ch == KEY_LEFT && canMoveLeft() && canMoveDown()) {
        matrix[block_y][block_x] = ' ';
        block_x--;}
    else if (ch == KEY_RIGHT && canMoveRight() && canMoveDown()) {
        matrix[block_y][block_x] = ' ';
        block_x++;}
}

bool s21_tetris::canMoveLeft() {
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            if (symbols[row][col] != ' ') {
                if (block_x + col - 1 < 0 || matrix[block_y + row][block_x + col - 1] != ' ')
                    return false;
            }
        }
    }
    return true;
}

bool s21_tetris::canMoveRight() {
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            if (symbols[row][col] != ' ') {
                if (block_x + col + 1 >= WIDTH || matrix[block_y + row][block_x + col + 1] != ' ')
                    return false;
            }
        }
    }
    return true;
}

bool s21_tetris::canMoveDown() {
    // Проверяем каждую клетку блока
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            // Если текущая точка существует и не равна пустому пространству
            if (symbols[row][col] != ' ') {
                // Проверяем, что новая позиция доступна и не превышает нижний край поля
                if ((block_y + row + 1 >= HEIGHT) ||
                    (matrix[block_y + row + 1][block_x + col] != ' ')) {
                    return false; // Нельзя двигать вниз
                }
            }
        }
    }
    return true; // Можно двигать вниз
}

void s21_tetris::draw() {
    clear(); // Очистка экрана
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            mvaddch(y, x, matrix[y][x]); // Отрисовка поля
        }
    }
    for (int row = 0; row < rows ; row++) {
        for (int col = 0; col < cols; col++) {
            mvaddch(block_y + row, block_x + col, symbols[row][col]);  // Подставляем элемент массива
        }
    }
    refresh(); // Обновление экрана
}

void s21_tetris::dropBlock() {

    // Двигаем блок вниз, если это возможно
        if (canMoveDown()) {
            //Убираем блок с текущей позиции
             for (int row = 0; row < rows; row++) {
                for (int col = 0; col < cols; col++) {
                    matrix[block_y + row][block_x + col] = ' ';  // Подставляем элемент массива

                }
            }
             block_y++; // Двигаем блок вниз
            // Устанавливаем новый блок
            for (int row = 0; row < rows; row++) {
               for (int col = 0; col < cols; col++) {
                   matrix[block_y + row][block_x + col] = symbols[row][col];  // Подставляем элемент массива

               }
           }
        }
        else {
                // Блок не может двигаться дальше, добавляем его на поле
                for (int row = 0; row < rows; row++) {
                    for (int col = 0; col < cols; col++) {
                        matrix[block_y + row][block_x + col] = symbols[row][col];  // Сохраняем блоки на поле
                    }
                }
              //  createNewBlock(); // Создаём новый блок
            }
}

// void s21_tetris::dropBlock() {

//     // Двигаем блок вниз, если это возможно
//         if (canMoveDown()) {
//             // Убираем блок с текущей позиции
//             matrix[block_y][block_x] = ' ';
//             block_y++; // Двигаем блок вниз
//             // Устанавливаем новый блок
//             matrix[block_y][block_x] = '@';
//         }
//         else {
//                 // Блок не может двигаться дальше, добавляем его на поле
//                 matrix[block_y][block_x] = '@';

//              //   createNewBlock(); // Создаём новый блок
//             }
// }
void s21_tetris::run(){

    initscr(); // Инициализация ncurses
    keypad(stdscr, 1);
    noecho(); // Отключение вывода символов на экран
    curs_set(FALSE); // Скрыть курсор
    cbreak(); // Включение режима cbreak для считывания вводимых символов
    endwin(); // Завершение работы с ncurses
}
