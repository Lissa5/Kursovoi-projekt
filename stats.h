#ifndef STATS_H
#define STATS_H

#define LCL 20.0
#define UCL 60.0

#define BORDER_1 10.0
#define BORDER_2 30.0

#define K1 3.0
#define B1 2.0
#define K2 1.5
#define B2 17.0
#define K3 0.7
#define B3 41.0


typedef enum {
    STATE_BELOW = -1,
    STATE_NORMAL = 0,
    STATE_ABOVE = 1
} ProcessState;


typedef struct {
    double sum;
    int    count;
    int    above;
} Stats;


float compute_q(float x);

ProcessState check_control(float q);

void stats_init(Stats* s);

void stats_add(Stats* s, float q);

void stats_print(const Stats* s);

#endif /* STATS_H */