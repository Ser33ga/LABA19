#ifndef SORTING_H
#define SORTING_H

#define MIN_ARRAY_SIZE 1
#define MAX_ARRAY_SIZE 100000
#define MAX_PRINT_ELEMENTS 30
#define DEMO_ARRAY_SIZE 12

#define RAND_MIN_VAL -1000
#define RAND_MAX_VAL 1000
#define DEMO_MIN_VAL -50
#define DEMO_MAX_VAL 50

#define PARTIAL_SORTED_PERCENT 75
#define NEARLY_SORTED_MAX_SHIFT 5

#define DATA_RANDOM 1
#define DATA_PARTIAL 2
#define DATA_REVERSED 3
#define DATA_NEARLY 4

#define EXP_SIZES_COUNT 3
#define EXP_TYPES_COUNT 4
#define EXP_ALGOS_COUNT 4

#define EXP_SIZE_SMALL 100
#define EXP_SIZE_MEDIUM 1000
#define EXP_SIZE_LARGE 10000

#define EXP_RUNS_SMALL 50
#define EXP_RUNS_MEDIUM 50
#define EXP_RUNS_LARGE 10

#define MENU_EXIT 0
#define MENU_SINGLE_TEST 1
#define MENU_EXPERIMENT 2
#define MENU_DEMO_CHECK 3

void sort_bubble(int *ptrarr, int n);
void sort_kokteil(int *ptrarr, int n);
void sort_select(int *ptrarr, int n);
void sort_insert(int *ptrarr, int n);

int *full_array(int *ptrarr, int n);
int put_array(int *ptrarr, int n);

int *fill_array_by_type(int *ptrarr, int n, int data_type);
void copy_array(const int *src, int *dst, int n);
int is_sorted(const int *ptrarr, int n);
double measure_sort(void (*sort_fn)(int *, int), const int *base_arr, int *work_arr, int n, int runs);

void clear_input_buffer(void);
int read_int_in_range(const char *prompt, int min_val, int max_val);

void run_single_test(void);
void run_experiment(void);
void run_demo_check(void);

#endif
