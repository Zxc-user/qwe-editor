#ifndef TERMINAL_H
#define TERMINAL_H

// Включаем режим без эха и каноничности, настраиваем мышь
void enableRawMode(void);

// Восстанавливает исходные настройки терминала
void disableRawMode(void);

// Обрабатывает поток символов от мыши
void mouseF(char ch);

#endif
