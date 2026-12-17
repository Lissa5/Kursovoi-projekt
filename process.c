#include "process.h"
#include <stdio.h>
#include <float.h>

/* Удаляет оставшиеся символы текущей строки ввода */
void clear_input_line(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Очистка строки */
    }
}

/* Создаёт файл с тестовыми значениями */
void create_file(const char* path)
{
    FILE* out = fopen(path, "w");

    if (out == NULL) {
        fprintf(stderr, "Ошибка создания файла %s!\n", path);
        return;
    }

    fprintf(out, "5\n20\n40\n15\n8\n");
    fclose(out);

    printf("Файл %s успешно создан!\n\n", path);
}

/* Выводит исходное значение, результат и состояние измерения */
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

/* Читает и обрабатывает данные из файла или стандартного ввода */
int process_file(const char* filename, const ControlParams* p)
{
    FILE* in;
    int close_file = 1;
    int read_result;
    float x;
    Stats s;

    /* Если имя файла равно "-", используем стандартный ввод */
    if (filename[0] == '-' && filename[1] == '\0') {
        in = stdin;
        close_file = 0;
    }
    else {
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

        if (!(x >= 0.0f) || x > FLT_MAX) {
            fprintf(stderr, "Ошибка! Значение должно быть неотрицательным числом.\n");

            if (close_file)
                fclose(in);

            return 0;
        }

        /* Не допускаем обработку более 100 измерений */
        if (s.count >= MAX_MEASUREMENTS) {
            fprintf(stderr, "Ошибка! Допускается не более 100 измерений.\n");

            if (close_file)
                fclose(in);

            return 0;
        }

        {
            float q;
            ProcessState state;

            q = compute_q(x);

            state = check_control(q, p);

            stats_add(&s, q, p);

            print_measurement(s.count, x, q, state);
        }
    }

    if (close_file)
        fclose(in);

    if (s.count == 0) {
        fprintf(stderr, "Файл не содержит измерений.\n");
        return 0;
    }

    stats_print(&s);

    return 1;
}

/* Запрашивает и обрабатывает измерения, введённые пользователем */
int process_manual(const ControlParams* p)
{
    int n;
    int i;
    Stats s;

    printf("\nВведите количество измерений (1-100): ");

    if (scanf("%d", &n) != 1) {
        fprintf(stderr, "Ошибка! Введите целое число.\n");
        clear_input_line();
        return 0;
    }

    if (n < 1 || n > MAX_MEASUREMENTS) {
        fprintf(stderr, "Ошибка! Количество должно быть от 1 до 100.\n");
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

        if (!(x >= 0.0f) || x > FLT_MAX) {
            fprintf(stderr, "Ошибка! Значение должно быть неотрицательным числом.\n");
            return 0;
        }

        q = compute_q(x);

        state = check_control(q, p);

        stats_add(&s, q, p);

        print_measurement(i + 1, x, q, state);
    }

    stats_print(&s);

    return 1;
}