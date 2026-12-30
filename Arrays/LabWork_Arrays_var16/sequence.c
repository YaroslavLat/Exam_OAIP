#include "sequence.h"
#include <stdio.h>

static void clear_input_buffer(void)
{
    int ch = 0;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

int read_int_in_range(const char *prompt, int min_val, int max_val)
{
    int value = 0;
    int status = 0;

    while (1)
    {
        printf("%s", prompt);
        status = scanf("%d", &value);
        if (status != 1)
        {
            printf("Ошибка ввода: введите целое число.\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();
        if (value < min_val || value > max_val)
        {
            printf("Ошибка: значение должно быть в диапазоне [%d; %d].\n", min_val, max_val);
            continue;
        }
        return value;
    }
}

void print_sequence(const int *arr, size_t n, const char *title)
{
    if (arr == NULL)
    {
        return;
    }
    printf("\n%s (логический размер n = %zu, вместимость = %d):\n", title, n, MAX_CAPACITY);
    if (n == 0)
    {
        printf("  [последовательность пуста]\n");
        return;
    }
    for (size_t i = 0; i < n; ++i)
    {
        printf("  [%zu] = %d\n", i, arr[i]);
    }
}

void print_filtered(const FilteredSteps *filtered, const char *title)
{
    if (filtered == NULL)
    {
        return;
    }
    printf("\n%s (найдено: %zu):\n", title, filtered->count);
    if (filtered->count == 0)
    {
        printf("  Нет дней ниже цели (цель выполнена каждый день).\n");
        return;
    }
    for (size_t i = 0; i < filtered->count; ++i)
    {
        printf("  исходный индекс [%zu] -> %d шагов\n",
               filtered->orig_indices[i],
               filtered->values[i]);
    }
}

/* Многопроходный расчёт (для эксперимента уровня 9) */
int calc_stats_multi_pass(const int *arr, size_t n, StepsStats *out, size_t *visits)
{
    if (arr == NULL || out == NULL)
    {
        return SEQ_ERR_NULL;
    }
    if (n == 0)
    {
        return SEQ_ERR_EMPTY;
    }

    size_t local_visits = 0;

    /* Проход 1: сумма */
    long long sum = 0;
    for (size_t i = 0; i < n; ++i)
    {
        sum += arr[i];
        ++local_visits;
    }

    /* Проход 2: максимум и его первая позиция */
    int max_val = arr[0];
    size_t best_idx = 0;
    ++local_visits;
    for (size_t i = 1; i < n; ++i)
    {
        ++local_visits;
        if (arr[i] > max_val)
        {
            max_val = arr[i];
            best_idx = i;
        }
    }

    out->sum = sum;
    out->average = (double)sum / (double)n;
    out->max_steps = max_val;
    out->best_day_idx = best_idx;

    if (visits != NULL)
    {
        *visits = local_visits;
    }
    return SEQ_OK;
}

/* Объединённый однопроходный расчёт */
int calc_stats_single_pass(const int *arr, size_t n, StepsStats *out, size_t *visits)
{
    if (arr == NULL || out == NULL)
    {
        return SEQ_ERR_NULL;
    }
    if (n == 0)
    {
        return SEQ_ERR_EMPTY;
    }

    long long sum = arr[0];
    int max_val = arr[0];
    size_t best_idx = 0;
    size_t local_visits = 1;

    for (size_t i = 1; i < n; ++i)
    {
        sum += arr[i];
        if (arr[i] > max_val)
        {
            max_val = arr[i];
            best_idx = i;
        }
        ++local_visits;
    }

    out->sum = sum;
    out->average = (double)sum / (double)n;
    out->max_steps = max_val;
    out->best_day_idx = best_idx;

    if (visits != NULL)
    {
        *visits = local_visits;
    }
    return SEQ_OK;
}

/* Фильтрация дней строго ниже цели (< goal) с сохранением порядка и индексов */
int filter_below_goal(
    const int *arr,
    size_t n,
    int goal,
    FilteredSteps *out,
    size_t *first_below_idx,
    int *found)
{
    if (arr == NULL || out == NULL || found == NULL)
    {
        return SEQ_ERR_NULL;
    }

    out->count = 0;
    *found = 0;
    if (first_below_idx != NULL)
    {
        *first_below_idx = 0;
    }

    for (size_t i = 0; i < n; ++i)
    {
        if (arr[i] < goal)
        {
            if (*found == 0)
            {
                *found = 1;
                if (first_below_idx != NULL)
                {
                    *first_below_idx = i;
                }
            }
            out->values[out->count] = arr[i];
            out->orig_indices[out->count] = i;
            ++out->count;
        }
    }
    return SEQ_OK;
}

/* Вставка со сдвигом справа налево. Допустима позиция 0..n */
int insert_day(int *arr, size_t *n, size_t cap, size_t pos, int value)
{
    if (arr == NULL || n == NULL)
    {
        return SEQ_ERR_NULL;
    }
    if (*n >= cap)
    {
        return SEQ_ERR_FULL;
    }
    if (pos > *n)
    {
        return SEQ_ERR_BOUNDS;
    }
    if (value < MIN_STEPS || value > MAX_STEPS)
    {
        return SEQ_ERR_VALUE;
    }

    for (size_t i = *n; i > pos; --i)
    {
        arr[i] = arr[i - 1];
    }
    arr[pos] = value;
    ++(*n);
    return SEQ_OK;
}

/* Удаление со сдвигом слева направо. Допустима позиция 0..n-1 */
int delete_day(int *arr, size_t *n, size_t pos)
{
    if (arr == NULL || n == NULL)
    {
        return SEQ_ERR_NULL;
    }
    if (*n == 0)
    {
        return SEQ_ERR_EMPTY;
    }
    if (pos >= *n)
    {
        return SEQ_ERR_BOUNDS;
    }

    for (size_t i = pos; i + 1 < *n; ++i)
    {
        arr[i] = arr[i + 1];
    }
    --(*n);
    return SEQ_OK;
}

/* Проверка индексных и предметных инвариантов (уровень 8) */
int check_invariants(const int *arr, size_t n, size_t cap, int goal)
{
    if (arr == NULL || n > cap || goal < MIN_STEPS || goal > MAX_STEPS)
    {
        return 0;
    }
    for (size_t i = 0; i < n; ++i)
    {
        if (arr[i] < MIN_STEPS || arr[i] > MAX_STEPS)
        {
            return 0;
        }
    }
    return 1;
}