#include<termios.h>
#include<unistd.h>
#include<terminal.h>

static struct termios orig_termios; //переменная стурукуры для записи базовых настроек терминала

void terminal_enable_raw_mode(void){
    struct termios raw; //переменная для хранения копии настроек терминала => новые настройки
    
    tcgetattr(STDIN_FILENO, &orig_termios); //берем текущие настройки терминала
    raw = orig_termios; // суем их в raw // копирование

    //изменяем в raw исходные настройки для тетриса
    raw.c_lflag &= ~(ICANON | ECHO); //убираем ввод по enter и показ вводимых символов
    raw.c_cc[VMIN] = 0; // читать 0 байт <=> не ждать ни одного нажатия
    raw.c_cc[VTIME] = 0; // время ожидание 0 ms

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw); //применение настроек терминала из raw
}

void terminal_disable_raw_mode(void){
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios); // возврат настроек по умолчанию
}





