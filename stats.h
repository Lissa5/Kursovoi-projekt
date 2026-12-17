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

/* Возможные состояния измерения */
typedef enum {
    STATE_BELOW,
    STATE_NORMAL,
    STATE_ABOVE
} ProcessState;

/* Контрольные границы */
typedef struct {
    double lcl;
    double ucl;
} ControlParams;

/* Накопленные статистические показатели */
typedef struct {
    double sum;
    int count;
    int above;
} Stats;

/* Прототипы функций расчёта */
float compute_q(float x);
ProcessState check_control(float q, const ControlParams* p);
void stats_init(Stats* s);
void stats_add(Stats* s, float q, const ControlParams* p);
void stats_print(const Stats* s);

#endif