#ifndef SEQUENCE_H
#define SEQUENCE_H

#include <stddef.h>

/* Физическая вместимость массива по условию: n в диапазоне 1..100 */
#define MAX_CAPACITY 100
#define MIN_STEPS 0
#define MAX_STEPS 200000

/* Коды возврата операций */
#define SEQ_OK 0
#define SEQ_ERR_NULL 1
#define SEQ_ERR_BOUNDS 2
#define SEQ_ERR_FULL 3
#define SEQ_ERR_EMPTY 4
#define SEQ_ERR_VALUE 5

/* Структура для хранения агрегированных характеристик варианта 16 */
typedef struct
{
    long long sum;
    double average;
    int max_steps;
    size_t best_day_idx; /* Индекс с 0 (для вывода пользователю +1) */
} StepsStats;

/* Структура для результата фильтрации с сохранением исходных индексов */
typedef struct
{
    int values[MAX_CAPACITY];
    size_t orig_indices[MAX_CAPACITY];
    size_t count;
} FilteredSteps;

/* Безопасный ввод */
int read_int_in_range(const char *prompt, int min_val, int max_val);
void print_sequence(const int *arr, size_t n, const char *title);
void print_filtered(const FilteredSteps *filtered, const char *title);

/* Агрегирование, поиск и фильтрация */
int calc_stats_multi_pass(const int *arr, size_t n, StepsStats *out, size_t *visits);
int calc_stats_single_pass(const int *arr, size_t n, StepsStats *out, size_t *visits);
int filter_below_goal(
    const int *arr,
    size_t n,
    int goal,
    FilteredSteps *out,
    size_t *first_below_idx,
    int *found);

/* Корректировка со сдвигом */
int insert_day(int *arr, size_t *n, size_t cap, size_t pos, int value);
int delete_day(int *arr, size_t *n, size_t pos);

/* Проверка инвариантов (уровень 8) */
int check_invariants(const int *arr, size_t n, size_t cap, int goal);

#endif