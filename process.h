#ifndef PROCESS_H
#define PROCESS_H

#include "stats.h"

/* Создаёт тестовый файл */
void create_file(const char* path);

/* Выводит информацию об одном измерении */
void print_measurement(int index, float x, float q, ProcessState state);

/* Обрабатывает файл или стандартный ввод */
int process_file(const char* filename, const ControlParams* p);

/* Выполняет ручной ввод измерений */
int process_manual(const ControlParams* p);

/* Очищает оставшуюся часть строки после ошибки ввода */
void clear_input_line(void);

#endif