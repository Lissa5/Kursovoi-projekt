#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>

#include "stats.h"

#define MAX_N 100

static void create_file(const char *path);
static int read_integer(int *value);
static int parse_float(const char *line, float *value);
static int process_stream(const char *filename, const ControlParams *p);
static int process_manual(const ControlParams *p);

/**
 * @brief Точка входа в программу.
 * @return 0 при успешном завершении
 */
int main(void)
{
    char filename[256] = "temp.txt";
    ControlParams params = { LCL_DEFAULT, UCL_DEFAULT };
    int choice;

    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");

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
        printf("3. Настроить контрольные границы LCL/UCL\n");
        printf("4. Показать контрольные границы\n");
        printf("5. Ввести данные вручную\n");
        printf("6. Создать тестовый файл temp.txt\n");
        printf("0. Выход\n");
        printf("====================================\n");
        printf("Выберите пункт меню: ");

        if (!read_integer(&choice)) {
            fprintf(stderr, "Ошибка! Введите целое число.\n");
            continue;
        }

        switch (choice) {
        case 1:
            process_stream(filename, &params);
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

        case 3: {
            float lcl, ucl;
            printf("Введите новую нижнюю границу LCL: ");
            if (!parse_float_from_console(&lcl)) {
                fprintf(stderr, "Ошибка! Некорректное значение LCL.\n");
                break;
            }
            printf("Введите новую верхнюю границу UCL: ");
            if (!parse_float_from_console(&ucl)) {
                fprintf(stderr, "Ошибка! Некорректное значение UCL.\n");
                break;
            }
            if (lcl >= ucl) {
                fprintf(stderr, "Ошибка! Должно выполняться LCL < UCL.\n");
                break;
            }
            params.lcl = lcl;
            params.ucl = ucl;
            printf("Границы обновлены: LCL = %.2f, UCL = %.2f\n",
                   params.lcl, params.ucl);
            break;
        }

        case 4:
            printf("\nКонтрольные границы:\n");
            printf("LCL = %.2f\n", params.lcl);
            printf("UCL = %.2f\n", params.ucl);
            break;

        case 5:
            process_manual(&params);
            break;

        case 6:
            create_file("temp.txt");
            break;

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

/**
 * @brief Создаёт файл с тестовыми данными.
 * @param path Путь к создаваемому файлу
 */
static void create_file(const char *path)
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

/**
 * @brief Читает целое число из строки стандартного ввода.
 * @param value Указатель для сохранения результата
 * @return 1 при успехе, 0 при ошибке
 */
static int read_integer(int *value)
{
    char line[256];
    char *end;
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

/**
 * @brief Разбирает неотрицательное число из строки.
 * @param line Входная строка (не модифицируется)
 * @param value Указатель для сохранения результата
 * @return 1 — число корректно; 0 — пустая строка/пропуск; -1 — ошибка
 */
static int parse_float(const char *line, float *value)
{
    char *end;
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

/**
 * @brief Читает неотрицательное число из стандартного ввода.
 * @param value Указатель для сохранения результата
 * @return 1 при успехе, 0 при ошибке
 */
static int parse_float_from_console(float *value)
{
    char line[256];
    int r;

    if (fgets(line, sizeof(line), stdin) == NULL) return 0;
    r = parse_float(line, value);
    return r == 1;
}

/**
 * @brief Потоково обрабатывает файл или stdin.
 * @param filename Имя файла или "-" для stdin
 * @param p Параметры контроля
 * @return 1 при успехе, 0 при ошибке
 */
static int process_stream(const char *filename, const ControlParams *p)
{
    FILE *in;
    char line[256];
    Stats s;
    int result;

    if (strcmp(filename, "-") == 0) {
        in = stdin;
        printf("\nЧтение данных из стандартного ввода (введите значения, затем Ctrl+D):\n");
    } else {
        in = fopen(filename, "r");
        if (in == NULL) {
            fprintf(stderr, "Ошибка! Не удалось открыть файл %s\n", filename);
            return 0;
        }
        printf("\nОбработка файла: %s\n", filename);
    }

    stats_init(&s);

    while (fgets(line, sizeof(line), in) != NULL) {
        float x, q;
        ProcessState state;

        result = parse_float(line, &x);
        if (result == 0) continue;
        if (result == -1) {
            fprintf(stderr, "Ошибка! В файле обнаружено некорректное значение.\n");
            if (in != stdin) fclose(in);
            return 0;
        }

        q = compute_q(x);
        state = check_control(q, p);
        stats_add(&s, q, p);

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

/**
 * @brief Потоковый ручной ввод измерений (без массива).
 * @param p Параметры контроля
 * @return 1 при успехе, 0 при ошибке
 */
static int process_manual(const ControlParams *p)
{
    int n, i;
    Stats s;

    printf("\nВведите количество измерений (1-%d): ", MAX_N);
    if (!read_integer(&n)) {
        fprintf(stderr, "Ошибка! Необходимо ввести целое число.\n");
        return 0;
    }
    if (n < 1 || n > MAX_N) {
        fprintf(stderr, "Ошибка! Количество измерений должно быть от 1 до %d.\n", MAX_N);
        return 0;
    }

    stats_init(&s);

    for (i = 0; i < n; i++) {
        float x, q;
        ProcessState state;

        printf("Введите значение X[%d]: ", i + 1);
        if (!parse_float_from_console(&x)) {
            fprintf(stderr, "Ошибка! Значение должно быть неотрицательным числом.\n");
            return 0;
        }

        q = compute_q(x);
        state = check_control(q, p);
        stats_add(&s, q, p);

        printf("X = %.2f\n", x);
        printf("Q(X) = %.2f\n", q);
        if (state == STATE_BELOW)
            printf("Состояние: ниже нормы\n");
        else if (state == STATE_NORMAL)
            printf("Состояние: в пределах нормы\n");
        else
            printf("Состояние: выше нормы\n");
    }

    stats_print(&s);
    return 1;
}
