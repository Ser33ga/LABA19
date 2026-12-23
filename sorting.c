#define _CRT_SECURE_NO_WARNINGS
#include "sorting.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef void (*sort_func_t)(int *, int);

static int rand_in_range(int min_val, int max_val) {
    int span = max_val - min_val + 1;
    return min_val + (rand() % span);
}

void sort_bubble(int *ptrarr, int n) {
    int i, j, temp;

    if (ptrarr == NULL || n < 2) {
        return;
    }

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (ptrarr[j] > ptrarr[j + 1]) {
                temp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = temp;
            }
        }
    }
}

void sort_kokteil(int *ptrarr, int n) {
    int left, right, i, temp, swapped;

    if (ptrarr == NULL || n < 2) {
        return;
    }

    left = 0;
    right = n - 1;
    swapped = 1;

    while (left < right && swapped) {
        swapped = 0;

        for (i = left; i < right; i++) {
            if (ptrarr[i] > ptrarr[i + 1]) {
                temp = ptrarr[i];
                ptrarr[i] = ptrarr[i + 1];
                ptrarr[i + 1] = temp;
                swapped = 1;
            }
        }
        right--;

        if (!swapped) {
            break;
        }

        swapped = 0;
        for (i = right; i > left; i--) {
            if (ptrarr[i - 1] > ptrarr[i]) {
                temp = ptrarr[i - 1];
                ptrarr[i - 1] = ptrarr[i];
                ptrarr[i] = temp;
                swapped = 1;
            }
        }
        left++;
    }
}

void sort_select(int *ptrarr, int n) {
    int i, j, min_idx, temp;

    if (ptrarr == NULL || n < 2) {
        return;
    }

    for (i = 0; i < n - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < n; j++) {
            if (ptrarr[j] < ptrarr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            temp = ptrarr[i];
            ptrarr[i] = ptrarr[min_idx];
            ptrarr[min_idx] = temp;
        }
    }
}

void sort_insert(int *ptrarr, int n) {
    int i, j, key;

    if (ptrarr == NULL || n < 2) {
        return;
    }

    for (i = 1; i < n; i++) {
        key = ptrarr[i];
        j = i - 1;
        while (j >= 0 && ptrarr[j] > key) {
            ptrarr[j + 1] = ptrarr[j];
            j--;
        }
        ptrarr[j + 1] = key;
    }
}

int *full_array(int *ptrarr, int n) {
    int i;

    if (ptrarr == NULL || n <= 0) {
        return NULL;
    }

    for (i = 0; i < n; i++) {
        ptrarr[i] = rand_in_range(RAND_MIN_VAL, RAND_MAX_VAL);
    }

    return ptrarr;
}

int put_array(int *ptrarr, int n) {
    int i;

    if (ptrarr == NULL || n <= 0) {
        return 0;
    }

    for (i = 0; i < n; i++) {
        printf("%d", ptrarr[i]);
        if (i + 1 < n) {
            printf(" ");
        }
    }
    printf("\n");

    return n;
}

int *fill_array_by_type(int *ptrarr, int n, int data_type) {
    int i, pos, target, temp, unsorted_count;

    if (ptrarr == NULL || n <= 0) {
        return NULL;
    }

    if (data_type == DATA_RANDOM) {
        return full_array(ptrarr, n);
    }

    if (data_type == DATA_REVERSED) {
        for (i = 0; i < n; i++) {
            ptrarr[i] = n - i;
        }
        return ptrarr;
    }

    for (i = 0; i < n; i++) {
        ptrarr[i] = i + 1;
    }

    if (data_type == DATA_PARTIAL) {
        unsorted_count = (n * (100 - PARTIAL_SORTED_PERCENT)) / 100;
        for (i = 0; i < unsorted_count; i++) {
            pos = rand() % n;
            target = rand() % n;
            temp = ptrarr[pos];
            ptrarr[pos] = ptrarr[target];
            ptrarr[target] = temp;
        }
        return ptrarr;
    }

    if (data_type == DATA_NEARLY) {
        for (i = 0; i < n; i++) {
            target = i + rand_in_range(-NEARLY_SORTED_MAX_SHIFT, NEARLY_SORTED_MAX_SHIFT);
            if (target < 0) {
                target = 0;
            }
            if (target >= n) {
                target = n - 1;
            }
            temp = ptrarr[i];
            ptrarr[i] = ptrarr[target];
            ptrarr[target] = temp;
        }
        return ptrarr;
    }

    return full_array(ptrarr, n);
}

void copy_array(const int *src, int *dst, int n) {
    if (src == NULL || dst == NULL || n <= 0) {
        return;
    }
    memcpy(dst, src, (size_t)n * sizeof(int));
}

int is_sorted(const int *ptrarr, int n) {
    int i;

    if (ptrarr == NULL || n < 0) {
        return 0;
    }

    for (i = 1; i < n; i++) {
        if (ptrarr[i - 1] > ptrarr[i]) {
            return 0;
        }
    }

    return 1;
}

double measure_sort(sort_func_t sort_fn, const int *base_arr, int *work_arr, int n, int runs) {
    int r;
    clock_t t_start;
    double total_sec = 0.0;

    if (sort_fn == NULL || base_arr == NULL || work_arr == NULL || n <= 0 || runs <= 0) {
        return 0.0;
    }

    for (r = 0; r < runs; r++) {
        copy_array(base_arr, work_arr, n);
        t_start = clock();
        sort_fn(work_arr, n);
        total_sec += (double)(clock() - t_start) / CLOCKS_PER_SEC;
    }

    return total_sec / runs;
}

void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int read_int_in_range(const char *prompt, int min_val, int max_val) {
    int value;
    int res;

    while (1) {
        printf("%s", prompt);
        res = scanf("%d", &value);
        if (res == EOF) {
            return min_val;
        }
        clear_input_buffer();

        if (res == 1 && value >= min_val && value <= max_val) {
            return value;
        }
        printf("Ошибка ввода. Введите целое число от %d до %d.\n", min_val, max_val);
    }
}

void run_single_test(void) {
    int size, data_type, i;
    int *base_arr = NULL;
    int *work_arr = NULL;
    double elapsed;
    clock_t t_start;

    const char *algo_names[EXP_ALGOS_COUNT] = {
        "Выбором (sort_select)",
        "Пузырьковая (sort_bubble)",
        "Коктейльная (sort_kokteil)",
        "Вставками (sort_insert)"
    };
    sort_func_t algos[EXP_ALGOS_COUNT] = {
        sort_select,
        sort_bubble,
        sort_kokteil,
        sort_insert
    };

    size = read_int_in_range("\nВведите размер массива (1..100000): ", MIN_ARRAY_SIZE, MAX_ARRAY_SIZE);

    printf("Выберите тип исходных данных:\n");
    printf("1 - случайный массив\n");
    printf("2 - частично отсортированный (75%%)\n");
    printf("3 - обратно отсортированный\n");
    printf("4 - почти отсортированный\n");
    data_type = read_int_in_range("Ваш выбор: ", DATA_RANDOM, DATA_NEARLY);

    base_arr = (int *)malloc((size_t)size * sizeof(int));
    work_arr = (int *)malloc((size_t)size * sizeof(int));
    if (base_arr == NULL || work_arr == NULL) {
        printf("Ошибка выделения памяти.\n");
        free(base_arr);
        free(work_arr);
        return;
    }

    fill_array_by_type(base_arr, size, data_type);

    if (size <= MAX_PRINT_ELEMENTS) {
        printf("\nИсходный массив:\n");
        put_array(base_arr, size);
    }

    printf("\nРезультаты сортировки для n = %d:\n", size);
    printf("%-28s | %-12s | %s\n", "Алгоритм", "Время (с)", "Проверка");
    for (i = 0; i < EXP_ALGOS_COUNT; i++) {
        copy_array(base_arr, work_arr, size);
        t_start = clock();
        algos[i](work_arr, size);
        elapsed = (double)(clock() - t_start) / CLOCKS_PER_SEC;

        printf("%-28s | %-12.6f | %s\n",
               algo_names[i],
               elapsed,
               is_sorted(work_arr, size) ? "ОК" : "ОШИБКА");
    }

    if (size <= MAX_PRINT_ELEMENTS) {
        printf("\nОтсортированный массив:\n");
        put_array(work_arr, size);
    }

    free(base_arr);
    free(work_arr);
}

void run_experiment(void) {
    const int sizes[EXP_SIZES_COUNT] = {
        EXP_SIZE_SMALL,
        EXP_SIZE_MEDIUM,
        EXP_SIZE_LARGE
    };
    const int runs_per_size[EXP_SIZES_COUNT] = {
        EXP_RUNS_SMALL,
        EXP_RUNS_MEDIUM,
        EXP_RUNS_LARGE
    };
    const int data_types[EXP_TYPES_COUNT] = {
        DATA_RANDOM,
        DATA_PARTIAL,
        DATA_REVERSED,
        DATA_NEARLY
    };
    const char *type_names[EXP_TYPES_COUNT] = {
        "Случайный",
        "Частично отсорт. (75%)",
        "Обратно отсорт.",
        "Почти отсорт."
    };
    const char *algo_names[EXP_ALGOS_COUNT] = {
        "Выбором",
        "Пузырьковая",
        "Коктейльная",
        "Вставками"
    };
    sort_func_t algos[EXP_ALGOS_COUNT] = {
        sort_select,
        sort_bubble,
        sort_kokteil,
        sort_insert
    };

    int s, t, a;
    int n, runs;
    int *base_arr = NULL;
    int *work_arr = NULL;
    double times[EXP_ALGOS_COUNT];
    double best_time;
    double rel_speed;

    printf("\nВычислительный эксперимент (вариант 1: простые сортировки)\n");
    printf("Размеры: 100 (50 запусков), 1000 (50 запусков), 10000 (10 запусков)\n\n");
    printf("%-13s | %-7s | %-24s | %-11s | %s\n",
           "Алгоритм", "Размер", "Тип данных", "Время (с)", "Отн. скорость");

    for (s = 0; s < EXP_SIZES_COUNT; s++) {
        n = sizes[s];
        runs = runs_per_size[s];

        base_arr = (int *)malloc((size_t)n * sizeof(int));
        work_arr = (int *)malloc((size_t)n * sizeof(int));
        if (base_arr == NULL || work_arr == NULL) {
            printf("Ошибка выделения памяти для размера %d.\n", n);
            free(base_arr);
            free(work_arr);
            return;
        }

        for (t = 0; t < EXP_TYPES_COUNT; t++) {
            fill_array_by_type(base_arr, n, data_types[t]);
            best_time = -1.0;

            for (a = 0; a < EXP_ALGOS_COUNT; a++) {
                times[a] = measure_sort(algos[a], base_arr, work_arr, n, runs);
                if (times[a] > 0.0 && (best_time < 0.0 || times[a] < best_time)) {
                    best_time = times[a];
                }
            }

            for (a = 0; a < EXP_ALGOS_COUNT; a++) {
                if (best_time > 0.0) {
                    rel_speed = times[a] / best_time;
                } else {
                    rel_speed = 1.0;
                }
                printf("%-13s | %-7d | %-24s | %-11.6f | %.2fx\n",
                       algo_names[a],
                       n,
                       type_names[t],
                       times[a],
                       rel_speed);
            }
        }

        free(base_arr);
        free(work_arr);
    }
}

void run_demo_check(void) {
    int base_arr[DEMO_ARRAY_SIZE];
    int work_arr[DEMO_ARRAY_SIZE];
    int i;

    const char *algo_names[EXP_ALGOS_COUNT] = {
        "sort_bubble (пузырьковая)",
        "sort_kokteil (коктейльная)",
        "sort_select (выбором)",
        "sort_insert (вставками)"
    };
    sort_func_t algos[EXP_ALGOS_COUNT] = {
        sort_bubble,
        sort_kokteil,
        sort_select,
        sort_insert
    };

    for (i = 0; i < DEMO_ARRAY_SIZE; i++) {
        base_arr[i] = rand_in_range(DEMO_MIN_VAL, DEMO_MAX_VAL);
    }

    printf("\nИсходный массив (%d элементов):\n", DEMO_ARRAY_SIZE);
    put_array(base_arr, DEMO_ARRAY_SIZE);

    for (i = 0; i < EXP_ALGOS_COUNT; i++) {
        copy_array(base_arr, work_arr, DEMO_ARRAY_SIZE);
        algos[i](work_arr, DEMO_ARRAY_SIZE);
        printf("\n%s [%s]:\n", algo_names[i], is_sorted(work_arr, DEMO_ARRAY_SIZE) ? "ОК" : "ОШИБКА");
        put_array(work_arr, DEMO_ARRAY_SIZE);
    }
}
