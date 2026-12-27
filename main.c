#include <stdio.h>
#include <locale.h>

#include "stats.h"
#include "process.h"

/**
 * @brief Главная функция программы контроля концентрации вещества.
 * @return 0 при успешном завершении программы.
 */
int main(void)
{
    char filename[256] = "temp.txt";
    ControlParams params = { LCL_DEFAULT, UCL_DEFAULT };
    double q_values[MAX_MEASUREMENTS];
    int n = 0;
    int choice;
    int result;

    setlocale(LC_ALL, "Russian");

    printf("Программа контроля концентрации вещества.\n\n");

    do {
        printf("\n====================================\n");
        printf("1. Обработать данные из файла\n");
        printf("2. Изменить имя файла\n");
        printf("3. Настроить границы LCL/UCL\n");
        printf("4. Показать границы\n");
        printf("5. Ввести данные вручную\n");
        printf("6. Создать тестовый файл temp.txt\n");
        printf("0. Выход\n");
        printf("====================================\n");
        printf("Выберите пункт: ");

        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Ошибка! Введите номер пункта меню.\n");
            clear_input_line();
            continue;
        }

        switch (choice) {
        case 1:
            n = 0;

            result = process_file(filename, &params,
                                  q_values, MAX_MEASUREMENTS, &n);

            if (result)
                stats_print_array(q_values, n, &params);

            break;

        case 2:
            printf("Введите имя файла (или - для стандартного ввода): ");

            if (scanf("%255s", filename) != 1) {
                fprintf(stderr, "Ошибка ввода имени файла.\n");
                clear_input_line();
                break;
            }

            printf("Текущий файл: %s\n", filename);
            break;

        case 3: {
            float lcl;
            float ucl;

            printf("Введите LCL: ");

            if (scanf("%f", &lcl) != 1) {
                fprintf(stderr, "Ошибка! LCL должно быть числом.\n");
                clear_input_line();
                break;
            }

            printf("Введите UCL: ");

            if (scanf("%f", &ucl) != 1) {
                fprintf(stderr, "Ошибка! UCL должно быть числом.\n");
                clear_input_line();
                break;
            }

            if (!(lcl < ucl)) {
                fprintf(stderr, "Ошибка! Проверьте значения LCL и UCL.\n");
                break;
            }

            params.lcl = lcl;
            params.ucl = ucl;

            printf("Границы изменены: LCL = %.2f, UCL = %.2f\n",
                   lcl, ucl);
            break;
        }

        case 4:
            printf("\nLCL = %.2f\n", params.lcl);
            printf("UCL = %.2f\n", params.ucl);
            break;

        case 5:
            n = 0;

            result = process_manual(&params,
                                    q_values, MAX_MEASUREMENTS, &n);

            if (result)
                stats_print_array(q_values, n, &params);

            break;

        case 6:
            create_file("temp.txt");
            break;

        case 0:
            printf("Программа завершена.\n");
            break;

        default:
            printf("Такого пункта меню нет.\n");
        }

    } while (choice != 0);

    return 0;
}
