#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>

#define MAX_N 100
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

void create_file();
void show_menu();
int read_data(int* n, float x[]);
int read_value(char line[], float* x);
float compute_q(float x);
int check_control(float q);
float compute_mean(float q[], int n);
float compute_median(float q[], int n);
int count_above(float q[], int n);
int process_file(char filename[]);

int main()
{
    setlocale(LC_ALL, "Russian");
    int choice;
    char filename[100] = "temp.txt";
    create_file();
    do
    {
        show_menu();

        printf("Выберите действие: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Ошибка ввода пункта меню!\n");

            while (getchar() != '\n' && !feof(stdin))
            {
            }

            choice = -1;
            continue;
        }

        if (choice == 1)
        {
            process_file(filename);
        }
        else if (choice == 2)
        {
            printf("Введите имя входного файла: ");

            if (scanf("%99s", filename) != 1)
            {
                printf("Ошибка ввода имени файла!\n");
                strcpy(filename, "temp.txt");
            }
        }
        else if (choice == 3)
        {
            printf("\nКонтрольные границы:\n");
            printf("LCL = %.2f\n", LCL);
            printf("UCL = %.2f\n", UCL);
        }
        else if (choice == 4)
        {
            int n;
            int i;

            float x[MAX_N];
            float q[MAX_N];

            if (read_data(&n, x))
            {
                printf("\nРезультаты ручного ввода:\n");

                for (i = 0; i < n; i++)
                {
                    q[i] = compute_q(x[i]);

                    printf("\nИзмерение №%d\n", i + 1);
                    printf("X = %.2f мг/л\n", x[i]);
                    printf("Q = %.2f\n", q[i]);

                    if (check_control(q[i]) == -1)
                    {
                        printf("Состояние: ниже нормы\n");
                    }
                    else if (check_control(q[i]) == 1)
                    {
                        printf("Состояние: выше нормы\n");
                    }
                    else
                    {
                        printf("Состояние: в пределах нормы\n");
                    }
                }

                printf("\nСтатистические результаты:\n");

                printf("Среднее арифметическое: %.2f\n",
                    compute_mean(q, n));

                printf("Медиана: %.2f\n",
                    compute_median(q, n));

                printf("Количество значений выше UCL: %d\n",
                    count_above(q, n));

                printf("Доля превышений: %.2f\n",
                    (float)count_above(q, n) / n);

                printf("Доля в процентах: %.2f%%\n",
                    (float)count_above(q, n) / n * 100);
            }
            else
            {
                printf("Ошибка ввода данных!\n");
            }
        }
        else if (choice == 0)
        {
            printf("\nЗавершение программы.\n");
        }
        else
        {
            printf("\nТакого пункта меню нет!\n");
        }

    } while (choice != 0);

    return 0;
}
void create_file()
{
    FILE* out;
    char fname[] = "temp.txt";

    out = fopen(fname, "w");

    if (out == NULL)
    {
        printf("Ошибка создания файла!\n");
        return;
    }

    fprintf(out, "5\n");
    fprintf(out, "20\n");
    fprintf(out, "40\n");
    fprintf(out, "15\n");
    fprintf(out, "8\n");

    fclose(out);

    printf("Файл %s успешно создан!\n", fname);
}

void show_menu()
{
    printf("\n====================================\n");
    printf(" МОНИТОРИНГ КОНЦЕНТРАЦИИ ВЕЩЕСТВА\n");
    printf("====================================\n");

    printf("1. Обработать данные из файла\n");
    printf("2. Изменить имя входного файла\n");
    printf("3. Показать контрольные границы\n");
    printf("4. Ввести данные вручную\n");
    printf("0. Выход из программы\n");

    printf("====================================\n");
}

int read_data(int* n, float x[])
{
    int i;

    printf("Введите количество измерений (1-%d): ", MAX_N);

    if (scanf("%d", n) != 1)
    {
        return 0;
    }

    if (*n < 1 || *n > MAX_N)
    {
        return 0;
    }

    for (i = 0; i < *n; i++)
    {
        printf("Введите концентрацию %d: ", i + 1);

        if (scanf("%f", &x[i]) != 1)
        {
            return 0;
        }

        if (x[i] < 0 || !isfinite(x[i]))
        {
            return 0;
        }
    }

    return 1;
}

float compute_q(float x)
{
    if (x < BORDER_1)
    {
        return K1 * x + B1;
    }
    else if (x < BORDER_2)
    {
        return K2 * x + B2;
    }
    else
    {
        return K3 * x + B3;
    }
}

int check_control(float q)
{
    if (q < LCL)
    {
        return -1;
    }
    else if (q > UCL)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int read_value(char line[], float* x)
{
    char* p;
    char* end;

    p = line;

    while (isspace((unsigned char)*p))
    {
        p++;
    }

    if (*p == '\0')
    {
        return 0;
    }

    errno = 0;

    *x = strtof(p, &end);

    if (p == end || errno == ERANGE || !isfinite(*x))
    {
        return -1;
    }

    while (isspace((unsigned char)*end))
    {
        end++;
    }

    if (*end != '\0' || *x < 0)
    {
        return -1;
    }

    return 1;
}

float compute_mean(float q[], int n)
{
    int i;
    float sum = 0;

    for (i = 0; i < n; i++)
    {
        sum = sum + q[i];
    }

    return sum / n;
}
float compute_median(float q[], int n)
{
    int i;
    int j;

    float a[MAX_N];
    float temp;

    for (i = 0; i < n; i++)
    {
        a[i] = q[i];
    }

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - 1 - i; j++)
        {
            if (a[j] > a[j + 1])
            {
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }

    if (n % 2 == 1)
    {
        return a[n / 2];
    }
    else
    {
        return (a[n / 2 - 1] + a[n / 2]) / 2;
    }
}

int count_above(float q[], int n)
{
    int i;
    int count = 0;

    for (i = 0; i < n; i++)
    {
        if (q[i] > UCL)
        {
            count++;
        }
    }

    return count;
}

int process_file(char filename[])
{
    FILE* file;

    char line[256];

    int n = 0;
    int result;
    int state;
    int count;

    float x;
    float q[MAX_N];

    float mean;
    float median;
    float fraction;

    file = fopen(filename, "r");

    if (file == NULL)
    {
        printf("\nОшибка! Не удалось открыть файл %s\n", filename);
        return 0;
    }

    printf("\nОбработка файла: %s\n", filename);

    printf("------------------------------------\n");
    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (strchr(line, '\n') == NULL && !feof(file))
        {
            int ch;

            while ((ch = fgetc(file)) != '\n' && ch != EOF)
            {
            }

            printf("Ошибка: слишком длинная запись!\n");

            fclose(file);
            return 0;
        }

        result = read_value(line, &x);
        if (result == 0)
        {
            continue;
        }
        if (result == -1)
        {
            printf("Ошибка: некорректная запись в файле!\n");

            fclose(file);
            return 0;
        }
        if (n >= MAX_N)
        {
            printf("Ошибка: превышено количество измерений!\n");

            fclose(file);
            return 0;
        }
        q[n] = compute_q(x);
        state = check_control(q[n]);

        printf("\nИзмерение №%d\n", n + 1);

        printf("Концентрация X = %.2f мг/л\n", x);
        printf("Значение Q = %.2f\n", q[n]);

        if (state == -1)
        {
            printf("Состояние: НИЖЕ НОРМЫ\n");
        }
        else if (state == 1)
        {
            printf("Состояние: ВЫШЕ НОРМЫ\n");
        }
        else
        {
            printf("Состояние: В ПРЕДЕЛАХ НОРМЫ\n");
        }

        n++;
    }
    if (ferror(file))
    {
        printf("\nОшибка чтения файла!\n");

        fclose(file);
        return 0;
    }

    fclose(file);
    if (n == 0)
    {
        printf("\nФайл не содержит измерений!\n");
        return 0;
    }

    mean = compute_mean(q, n);
    median = compute_median(q, n);
    count = count_above(q, n);

    fraction = (float)count / n;

    printf("\n====================================\n");
    printf("       СТАТИСТИЧЕСКИЕ РЕЗУЛЬТАТЫ\n");
    printf("====================================\n");

    printf("Количество измерений: %d\n", n);

    printf("Среднее арифметическое: %.2f\n", mean);

    printf("Медиана: %.2f\n", median);

    printf("Количество значений выше UCL: %d\n", count);

    printf("Доля превышений: %.2f\n", fraction);

    printf("Доля в процентах: %.2f%%\n", fraction * 100);

    printf("====================================\n");

    printf("Обработка файла завершена.\n");

    return 1;
}
