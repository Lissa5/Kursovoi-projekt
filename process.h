#ifndef PROCESS_H
#define PROCESS_H

#include "stats.h"

/**
 * @brief Создаёт тестовый файл с набором значений.
 * @param path Путь к создаваемому файлу.
 */
void create_file(const char *path);

/**
 * @brief Выводит информацию об одном измерении.
 * @param index Номер измерения (с 1).
 * @param x Исходное значение концентрации.
 * @param q Рассчитанный показатель Q(x).
 * @param state Состояние измерения.
 */
void print_measurement(int index, float x, float q, ProcessState state);

/**
 * @brief Обрабатывает данные из файла или стандартного ввода.
 * @param filename Имя файла или "-" для stdin.
 * @param p Параметры контроля.
 * @param q_out Массив для записи рассчитанных значений Q.
 * @param capacity Ёмкость массива.
 * @param n_out Количество записанных элементов.
 * @return 1 при успешной обработке, 0 при ошибке.
 */
int process_file(const char *filename, const ControlParams *p,
                 double *q_out, int capacity, int *n_out);

/**
 * @brief Выполняет ручной ввод измерений.
 * @param p Параметры контроля.
 * @param q_out Массив для записи рассчитанных значений Q.
 * @param capacity Ёмкость массива.
 * @param n_out Количество записанных элементов.
 * @return 1 при успешной обработке, 0 при ошибке.
 */
int process_manual(const ControlParams *p,
                   double *q_out, int capacity, int *n_out);

/**
 * @brief Очищает оставшуюся часть строки после ошибки ввода.
 */
void clear_input_line(void);

#endif
