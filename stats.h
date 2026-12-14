#ifndef STATS_H
#define STATS_H

/* Значения по умолчанию для контрольных границ */
#define LCL_DEFAULT 20.0
#define UCL_DEFAULT 60.0

/* Границы кусочно-заданной функции Q(x) */
#define BORDER_1 10.0
#define BORDER_2 30.0

/* Коэффициенты преобразования Q(x) */
#define K1 3.0
#define B1 2.0
#define K2 1.5
#define B2 17.0
#define K3 0.7
#define B3 41.0

/** Состояние измерения относительно контрольных границ. */
typedef enum {
    STATE_BELOW,
    STATE_NORMAL,
    STATE_ABOVE
} ProcessState;

/** Параметры контроля процесса (контрольные границы). */
typedef struct {
    double lcl; /**< Нижняя контрольная граница */
    double ucl; /**< Верхняя контрольная граница */
} ControlParams;

/** Аккумулятор потоковой статистики. */
typedef struct {
    double sum;   /**< Сумма показателей Q */
    int    count; /**< Количество измерений */
    int    above; /**< Количество превышений UCL */
} Stats;

/**
 * @brief Вычисляет показатель Q(x) по кусочно-заданной формуле.
 * @param x Значение концентрации (x >= 0)
 * @return Преобразованный показатель Q
 */
float compute_q(float x);

/**
 * @brief Проверяет показатель Q относительно контрольных границ.
 * @param q Показатель Q
 * @param p Параметры контроля (LCL, UCL)
 * @return Состояние измерения (STATE_BELOW / STATE_NORMAL / STATE_ABOVE)
 */
ProcessState check_control(float q, const ControlParams *p);

/**
 * @brief Инициализирует аккумулятор статистики нулевыми значениями.
 * @param s Указатель на аккумулятор
 */
void stats_init(Stats *s);

/**
 * @brief Добавляет одно значение Q в аккумулятор статистики.
 * @param s Указатель на аккумулятор
 * @param q Значение показателя Q
 * @param p Параметры контроля (для подсчёта превышений UCL)
 */
void stats_add(Stats *s, float q, const ControlParams *p);

/**
 * @brief Выводит накопленную статистику на экран.
 * @param s Указатель на аккумулятор
 */
void stats_print(const Stats *s);

#endif /* STATS_H */
