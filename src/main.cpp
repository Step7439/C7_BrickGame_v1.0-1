#include "s21_tetris.h"
#include <ncurses.h>
#include <chrono>

#include <termios.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/types.h>
#include <fcntl.h>

//Функция для определения, были ли нажаты клавиши
bool kbhit() {
    struct timeval tv;
    fd_set fds;
    tv.tv_sec = 0;
    tv.tv_usec = 0;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds); // Устанавливаем дескриптор файла для чтения с клавиатуры
    select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv);
    return FD_ISSET(STDIN_FILENO, &fds);
}

int main() {
    s21_tetris tetris;
    tetris.run();
    initFigures();
    tetris.spawnFigure();

    using namespace chrono_literals;
    auto start_time = chrono::steady_clock::now();

    while (true) {

        tetris.initialize();

        auto current_time = chrono::steady_clock::now();
        chrono::duration<double> elapsed_seconds = current_time - start_time;

        if (elapsed_seconds.count() >= 1.0) {
            tetris.dropBlock();
            start_time = current_time;
        }
        if (kbhit()){
            int ch = getch();
            tetris.moving(ch);
        }

        tetris.draw();
    }
    return 0;
}

// int main() {
//   s21_tetris tetris;
//   tetris.run();

//  int ch = getch();
//   while (true) { // Основной игровой цикл

//     tetris.initialize();
//     timeout(1000);              // Устанавливаем задержку

//         while (true) {
//             int ch = getch();      // Получаем ввод пользователя

//             if (ch == ERR) {       // Если не было нажатий клавиш
//                 tetris.dropBlock();// Автоматически двигаем блок вниз
//             }else {
//                 tetris.moving(ch);     // Обрабатываем движение блока
//             }
//             tetris.draw();             // Рисуем игровое поле
//         }
//   }
//   return 0;
// }
