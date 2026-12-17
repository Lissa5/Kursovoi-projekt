#include "stats.h"
#include <stdio.h>

/* Вычисляет Q(x) по заданной кусочной формуле */
float compute_q(float x)
{
    if (x < BORDER_1)
        return K1 * x + B1;
    else if (x < BORDER_2)
        return K2 * x + B2;
    else
        return K3 * x + B3;
}

/* Определяет состояние измерения по контрольным границам */
ProcessState check_control(float q, const ControlParams* p)
{
    if (q < p->lcl)
        return STATE_BELOW;

    if (q > p->ucl)
        return STATE_ABOVE;

    return STATE_NORMAL;
}

/* Устанавливает начальные значения статистики */
void stats_init(Stats* s)
{
    s->sum = 0.0;
    s->count = 0;
    s->above = 0;
}

/* Добавляет очередное измерение в статистику */
void stats_add(Stats* s, float q, const ControlParams* p)
{
    s->sum += q;
    s->count++;

    if (q > p->ucl)
        s->above++;
}

/* Рассчитывает и выводит итоговые статистические показатели */
void stats_print(const Stats* s)
{
    double mean;
    double proportion;
    double percent;

    printf("\n====================================\n");
    printf("СТАТИСТИЧЕСКИЕ ПОКАЗАТЕЛИ\n");
    printf("====================================\n");

    if (s->count == 0) {
        printf("Нет измерений.\n");
        return;
    }

    mean = s->sum / s->count;
    proportion = (double)s->above / s->count;
    percent = proportion * 100.0;

    printf("Количество измерений: %d\n", s->count);
    printf("Среднее арифметическое: %.2f\n", mean);
    printf("Количество превышений UCL: %d\n", s->above);
    printf("Доля превышений: %.2f\n", proportion);
    printf("Процент превышений: %.2f%%\n", percent);

    printf("====================================\n");
}