#include "stats.h"
#include <stdio.h>

float compute_q(float x)
{
    if (x < BORDER_1)
        return K1 * x + B1;
    else if (x < BORDER_2)
        return K2 * x + B2;
    else
        return K3 * x + B3;
}

ProcessState check_control(float q, const ControlParams *p)
{
    if (q < p->lcl)
        return STATE_BELOW;

    if (q > p->ucl)
        return STATE_ABOVE;

    return STATE_NORMAL;
}

void stats_init(Stats *s)
{
    s->sum = 0.0;
    s->count = 0;
    s->above = 0;
}

void stats_add(Stats *s, float q, const ControlParams *p)
{
    s->sum += q;
    s->count++;

    if (q > p->ucl)
        s->above++;
}

void stats_print(const Stats *s)
{
    double mean;
    double proportion;
    double percent;

    printf("\n====================================\n");
    printf("СТАТИСТИКА ПО НАКОПИТЕЛЮ STATS\n");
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

double stats_mean(const double *data, int n)
{
    double sum = 0.0;
    int i;

    if (data == NULL || n <= 0)
        return 0.0;

    for (i = 0; i < n; i++)
        sum += data[i];

    return sum / n;
}

int stats_count_above(const double *data, int n, double ucl)
{
    int count = 0;
    int i;

    if (data == NULL || n <= 0)
        return 0;

    for (i = 0; i < n; i++) {
        if (data[i] > ucl)
            count++;
    }

    return count;
}

void stats_print_array(const double *data, int n, const ControlParams *p)
{
    double mean;
    double proportion;
    double percent;
    int above;

    printf("\n====================================\n");
    printf("СТАТИСТИКА ПО МАССИВУ\n");
    printf("====================================\n");

    if (data == NULL || p == NULL || n <= 0) {
        printf("Массив пуст.\n");
        return;
    }

    mean = stats_mean(data, n);
    above = stats_count_above(data, n, p->ucl);

    proportion = (double)above / n;
    percent = proportion * 100.0;

    printf("Количество измерений: %d\n", n);
    printf("Среднее арифметическое: %.2f\n", mean);
    printf("Количество превышений UCL: %d\n", above);
    printf("Доля превышений: %.2f\n", proportion);
    printf("Процент превышений: %.2f%%\n", percent);

    printf("====================================\n");
}
