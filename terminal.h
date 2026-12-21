#ifndef TERMINAL_H
#define TERMINAL_H

typedef enum{
    KEY_NONE = 0,	// Обычный символ для записи в буфер
    KEY_IGNORE = 1,	// Системный байт (мышь, начало escape), игнорируем
    KEY_TAB = 9,	// Tab
    KEY_ENTER = 13,	// Enter
    KEY_BACKSPACE = 127,	// Backspace

    // Специальные клавиши (начинаем с 1000, чтобы не пересекаться с char)

    KEY_UP = 1000,
    KEY_DOWN = 1001,
    KEY_RIGHT = 1002,
    KEY_LEFT = 1003,

    KEY_RKM = 1004,
    KEY_MKM = 1005,
    KEY_LKM = 1006,
	KEY_WHEEL_UP = 1007,
	KEY_WHEEL_DOWN = 1008,

}KeyCode;

extern int mouse_x;
extern int mouse_y;

void enable_raw_mode(void);

void disable_raw_mode(void);

int key_manag(char ch);

#endif
