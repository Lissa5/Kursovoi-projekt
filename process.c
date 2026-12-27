#include "process.h"
#include <stdio.h>

void clear_input_line(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void create_file(const char *path)
{
    FILE *out = fopen(path, "w");

    if (out == NULL) {
        fprintf(stderr, "Ошибка создания файла %s!\n", path);
        return;
    }

    fprintf(out, "5\n20\n40\n15\n8\n");
    fclose(out);

    printf("Файл %s успешно создан!\n\n", path);
}

void print_measurement(int index, float x, float q, ProcessState state)
{
    printf("\nИзмерение %d\n", index);
    printf("X = %.2f\n", x);
    printf("Q(X) = %.2f\n", q);

    if (state == STATE_BELOW)
        printf("Состояние: ниже нормы\n");
    else if (state == STATE_NORMAL)
        printf("Состояние: в пределах нормы\n");
    else
        printf("Состояние: выше нормы\n");
}

int process_file(const char *filename, const ControlParams *p,
                 double *q_out, int capacity, int *n_out)
{
    FILE *in;
    int close_file = 1;
    int read_result;
    float x;
    Stats s;

    if (n_out == NULL || q_out == NULL || p == NULL || capacity <= 0)
        return 0;

    *n_out = 0;

    if (filename[0] == '-' && filename[1] == '\0') {
        in = stdin;
        close_file = 0;
    } else {
        in = fopen(filename, "r");
    }

    if (in == NULL) {
        fprintf(stderr, "Ошибка! Не удалось открыть файл %s\n", filename);
        return 0;
    }

    printf("\nОбработка: %s\n",
           close_file ? filename : "стандартный ввод");

    stats_init(&s);

    while (1) {
        float q;
        ProcessState state;

        read_result = fscanf(in, "%f", &x);

        if (read_result == EOF) {
            if (ferror(in)) {
                fprintf(stderr, "Ошибка чтения данных.\n");

                if (close_file)
                    fclose(in);

                return 0;
            }

            break;
        }

        if (read_result != 1) {
            fprintf(stderr, "Ошибка! В файле обнаружено некорректное значение.\n");

            if (close_file)
                fclose(in);

            return 0;
        }

        if (!(x >= 0.0f)) {
            fprintf(stderr, "Ошибка! Значение должно быть неотрицательным числом.\n");

            if (close_file)
                fclose(in);

            return 0;
        }

        if (*n_out >= capacity) {
            fprintf(stderr, "Ошибка! Превышена ёмкость массива.\n");

            if (close_file)
                fclose(in);

            return 0;
        }

        q = compute_q(x);
        state = check_control(q, p);

        q_out[*n_out] = q;
        (*n_out)++;

        stats_add(&s, q, p);

        print_measurement(*n_out, x, q, state);
    }

    if (close_file)
        fclose(in);

    if (*n_out == 0) {
        fprintf(stderr, "Файл не содержит измерений.\n");
        return 0;
    }

    stats_print(&s);

    return 1;
}

int process_manual(const ControlParams *p,
                   double *q_out, int capacity, int *n_out)
{
    int n;
    int i;
    Stats s;

    if (n_out == NULL || q_out == NULL || p == NULL || capacity <= 0)
        return 0;

    *n_out = 0;

    printf("\nВведите количество измерений (1-100): ");

    if (scanf("%d", &n) != 1) {
        fprintf(stderr, "Ошибка! Введите целое число.\n");
        clear_input_line();
        return 0;
    }

    if (n < 1 || n > capacity) {
        fprintf(stderr, "Ошибка! Количество должно быть от 1 до %d.\n", capacity);
        return 0;
    }

    stats_init(&s);

    for (i = 0; i < n; i++) {
        float x;
        float q;
        ProcessState state;

        printf("Введите X[%d]: ", i + 1);

        if (scanf("%f", &x) != 1) {
            fprintf(stderr, "Ошибка! Некорректное число.\n");
            clear_input_line();
            return 0;
        }

        if (!(x >= 0.0f)) {
            fprintf(stderr, "Ошибка! Значение должно быть неотрицательным числом.\n");
            clear_input_line();
            return 0;
        }

        if (*n_out >= capacity) {
            fprintf(stderr, "Ошибка! Превышена ёмкость массива.\n");
            return 0;
        }

        q = compute_q(x);
        state = check_control(q, p);

        q_out[*n_out] = q;
        (*n_out)++;

        stats_add(&s, q, p);

        print_measurement(i + 1, x, q, state);
    }

    stats_print(&s);

    return 1;
}
