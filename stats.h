#ifndef STATS_H
#define STATS_H

#define LCL_DEFAULT 20.0
#define UCL_DEFAULT 60.0

#define BORDER_1 10.0
#define BORDER_2 30.0

#define K1 3.0
#define B1 2.0
#define K2 1.5
#define B2 17.0
#define K3 0.7
#define B3 41.0

#define MAX_MEASUREMENTS 100

typedef enum {
    STATE_BELOW,
    STATE_NORMAL,
    STATE_ABOVE
} ProcessState;

typedef struct {
    double lcl;
    double ucl;
} ControlParams;

typedef struct {
    double sum;
    int count;
    int above;
} Stats;

/**
 * @brief Вычисляет показатель Q(x) по кусочной формуле.
 * @param x Значение концентрации (x >= 0).
 * @return Преобразованный показатель Q.
 */
float compute_q(float x);

/**
 * @brief Проверяет показатель Q относительно контрольных границ.
 * @param q Показатель Q.
 * @param p Параметры контроля (LCL, UCL).
 * @return Состояние измерения (STATE_BELOW, STATE_NORMAL или STATE_ABOVE).
 */
ProcessState check_control(float q, const ControlParams *p);

/**
 * @brief Инициализирует накопитель статистики нулевыми значениями.
 * @param s Указатель на структуру Stats.
 */
void stats_init(Stats *s);

/**
 * @brief Добавляет одно значение Q в накопитель статистики.
 * @param s Указатель на структуру Stats.
 * @param q Значение показателя Q.
 * @param p Параметры контроля для подсчёта превышений UCL.
 */
void stats_add(Stats *s, float q, const ControlParams *p);

/**
 * @brief Выводит статистику по накопителю Stats.
 * @param s Указатель на структуру Stats.
 */
void stats_print(const Stats *s);

/**
 * @brief Рассчитывает среднее арифметическое по массиву.
 * @param data Указатель на массив значений Q.
 * @param n Количество элементов массива.
 * @return Среднее значение или 0 при n <= 0.
 */
double stats_mean(const double *data, int n);

/**
 * @brief Подсчитывает количество элементов массива, превышающих UCL.
 * @param data Указатель на массив значений Q.
 * @param n Количество элементов массива.
 * @param ucl Верхняя контрольная граница.
 * @return Количество превышений или 0 при n <= 0.
 */
int stats_count_above(const double *data, int n, double ucl);

/**
 * @brief Выводит статистику по массиву значений Q.
 * @param data Указатель на массив значений Q.
 * @param n Количество элементов массива.
 * @param p Параметры контроля (LCL, UCL).
 */
void stats_print_array(const double *data, int n, const ControlParams *p);

#endif
