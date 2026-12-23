#define _CRT_SECURE_NO_WARNINGS
#include "sorting.h"

#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    int choice;

    system("chcp 1251 > nul");
    setlocale(LC_CTYPE, "RUS");
    srand((unsigned int)time(NULL));

    printf("Лабораторная работа 19: алгоритмы сортировки и оценка их эффективности\n");

    do {
        printf("\nМеню:\n");
        printf("1 - Замер времени всех 4 сортировок на массиве заданного размера\n");
        printf("2 - Вычислительный эксперимент (100, 1000, 10000 элементов)\n");
        printf("3 - Демонстрация и проверка корректности на малом массиве\n");
        printf("0 - Выход\n");

        choice = read_int_in_range("Выберите пункт: ", MENU_EXIT, MENU_DEMO_CHECK);

        switch (choice) {
        case MENU_SINGLE_TEST:
            run_single_test();
            break;
        case MENU_EXPERIMENT:
            run_experiment();
            break;
        case MENU_DEMO_CHECK:
            run_demo_check();
            break;
        case MENU_EXIT:
            printf("Завершение работы программы.\n");
            break;
        default:
            break;
        }
    } while (choice != MENU_EXIT);

    return 0;
}
