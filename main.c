#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>

#include "stats.h"

#define MAX_N 100

static void create_file(void);

static int read_integer(int* value);

static int read_float_console(float* value);


static int parse_float_line(char line[], float* value);

static int read_data(int* n, float x[]);

static int process_stream(const char* filename);

int main(void)
{
    char filename[256] = "temp.txt";
    int choice;

    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");

    create_file();

    printf("====================================\n");
    printf(" ПРОГРАММА КОНТРОЛЯ КОНЦЕНТРАЦИИ\n");
    printf("====================================\n");
    printf("Программа выполняет контроль технологического\n");
    printf("процесса по концентрации вещества с границами\n");
    printf("LCL/UCL, вычисляет Q(x) и статистику.\n");
    printf("====================================\n\n");

    do {
        printf("====================================\n");
        printf(" АНАЛИЗ КОНЦЕНТРАЦИИ ВЕЩЕСТВА\n");
        printf("====================================\n");
        printf("1. Обработать данные из файла\n");
        printf("2. Изменить имя входного файла\n");
        printf("3. Показать контрольные границы\n");
        printf("4. Ввести данные вручную\n");
        printf("0. Выход\n");
        printf("====================================\n");
        printf("Выберите пункт меню: ");

        if (!read_integer(&choice)) {
            fprintf(stderr, "Ошибка! Введите целое число.\n");
            continue;
        }

        switch (choice) {
        case 1:
            process_stream(filename);
            break;

        case 2:
            printf("Введите новое имя файла ('-' для stdin): ");
            if (fgets(filename, sizeof(filename), stdin) != NULL) {
                filename[strcspn(filename, "\n")] = '\0';
                if (strlen(filename) == 0)
                    strcpy(filename, "temp.txt");
                else
                    printf("Текущее имя файла: %s\n", filename);
            }
            break;

        case 3:
            printf("\nКонтрольные границы:\n");
            printf("LCL = %.2f\n", LCL);
            printf("UCL = %.2f\n", UCL);
            break;

        case 4: {
            int n = 0;
            int i;
            float x[MAX_N];
            Stats s;

            if (!read_data(&n, x)) break;

            stats_init(&s);

            printf("\nРезультаты ручного ввода:\n");
            for (i = 0; i < n; i++) {
                float q = compute_q(x[i]);
                ProcessState state = check_control(q);

                stats_add(&s, q);

                printf("\nИзмерение %d\n", i + 1);
                printf("X = %.2f\n", x[i]);
                printf("Q(X) = %.2f\n", q);
                if (state == STATE_BELOW)
                    printf("Состояние: ниже нормы\n");
                else if (state == STATE_NORMAL)
                    printf("Состояние: в пределах нормы\n");
                else
                    printf("Состояние: выше нормы\n");
            }
            stats_print(&s);
            break;
        }

        case 0:
            printf("Программа завершена.\n");
            break;

        default:
            fprintf(stderr, "Такого пункта меню нет.\n");
        }

        printf("\n");
    } while (choice != 0);

    return 0;
}

static void create_file(void)
{
    FILE* out = fopen("temp.txt", "w");
    if (out == NULL) {
        fprintf(stderr, "Ошибка создания файла temp.txt!\n");
        return;
    }
    fprintf(out, "5\n20\n40\n15\n8\n");
    fclose(out);
    printf("Файл temp.txt успешно создан!\n\n");
}

static int read_integer(int* value)
{
    char line[256];
    char* end;
    long number;

    if (fgets(line, sizeof(line), stdin) == NULL) return 0;
    errno = 0;
    number = strtol(line, &end, 10);
    while (isspace((unsigned char)*end)) end++;
    if (errno != 0 || end == line || *end != '\0') return 0;
    if (number < -2147483647L || number > 2147483647L) return 0;
    *value = (int)number;
    return 1;
}

static int read_float_console(float* value)
{
    char line[256];
    char* end;
    float number;

    if (fgets(line, sizeof(line), stdin) == NULL) return 0;
    errno = 0;
    number = strtof(line, &end);
    while (isspace((unsigned char)*end)) end++;
    if (errno != 0 || end == line || *end != '\0') return 0;
    if (!isfinite(number) || number < 0) return 0;
    *value = number;
    return 1;
}

static int parse_float_line(char line[], float* value)
{
    char* end;
    float number;

    errno = 0;
    number = strtof(line, &end);
    while (isspace((unsigned char)*end)) end++;
    if (end == line) return 0;
    if (*end != '\0' || errno != 0) return -1;
    if (!isfinite(number) || number < 0) return -1;
    *value = number;
    return 1;
}

static int read_data(int* n, float x[])
{
    int i;

    printf("\nВведите количество измерений (1-%d): ", MAX_N);
    if (!read_integer(n)) {
        fprintf(stderr, "Ошибка! Необходимо ввести целое число.\n");
        return 0;
    }
    if (*n < 1 || *n > MAX_N) {
        fprintf(stderr, "Ошибка! Количество измерений должно быть от 1 до %d.\n", MAX_N);
        return 0;
    }
    for (i = 0; i < *n; i++) {
        printf("Введите значение X[%d]: ", i + 1);
        if (!read_float_console(&x[i])) {
            fprintf(stderr, "Ошибка! Значение должно быть неотрицательным числом.\n");
            return 0;
        }
    }
    return 1;
}

static int process_stream(const char* filename)
{
    FILE* in;
    char line[256];
    Stats s;
    int result;

    if (strcmp(filename, "-") == 0) {
        in = stdin;
        printf("\nЧтение данных из стандартного ввода (введите значения, затем Ctrl+D):\n");
    }
    else {
        in = fopen(filename, "r");
        if (in == NULL) {
            fprintf(stderr, "Ошибка! Не удалось открыть файл %s\n", filename);
            return 0;
        }
        printf("\nОбработка файла: %s\n", filename);
    }

    stats_init(&s);

    while (fgets(line, sizeof(line), in) != NULL) {
        float x;
        float q;
        ProcessState state;

        result = parse_float_line(line, &x);
        if (result == 0) continue;
        if (result == -1) {
            fprintf(stderr, "Ошибка! В файле обнаружено некорректное значение.\n");
            if (in != stdin) fclose(in);
            return 0;
        }

        q = compute_q(x);
        state = check_control(q);
        stats_add(&s, q);

        printf("\nИзмерение %d\n", s.count);
        printf("X = %.2f\n", x);
        printf("Q(X) = %.2f\n", q);
        if (state == STATE_BELOW)
            printf("Состояние: ниже нормы\n");
        else if (state == STATE_NORMAL)
            printf("Состояние: в пределах нормы\n");
        else
            printf("Состояние: выше нормы\n");
    }

    if (ferror(in)) {
        fprintf(stderr, "Ошибка при чтении файла.\n");
        if (in != stdin) fclose(in);
        return 0;
    }
    if (in != stdin) fclose(in);

    if (s.count == 0) {
        fprintf(stderr, "Файл не содержит измерений.\n");
        return 0;
    }

    stats_print(&s);
    return 1;
}