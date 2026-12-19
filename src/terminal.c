#include<termios.h>
#include<unistd.h>
#include"terminal.h"

static struct termios orig_termios; //переменная стуруктуры для записи базовых настроек терминала

void terminal_enable_raw_mode(void){
    struct termios raw; //переменная для хранения копии настроек терминала => новые настройки
    
    tcgetattr(STDIN_FILENO, &orig_termios); //берем текущие настройки терминала
    raw = orig_termios; // суем их в raw (копирование)

    //изменяем в raw исходные настройки для тетриса
    raw.c_lflag &= ~(ICANON | ECHO); //убираем ввод по enter и показ вводимых символов
    raw.c_cc[VMIN] = 0; // читать 0 байт <=> не ждать ни одного нажатия
    raw.c_cc[VTIME] = 0; // время ожидание 0 ms

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw); //применение настроек терминала из raw
}

void terminal_disable_raw_mode(void){
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios); // возврат настроек по умолчанию
}

int terminal_read_key(void){
    unsigned char c;
    ssize_t n = read(STDIN_FILENO, &c, 1); // signed size_t, тк read -> 1/0/-1 - смог ли что-то прочитать

    if(n <= 0){
        return -1;
    }
    return c; // если что-то было введено с клавы, то возвращаем эту клавишу
}



