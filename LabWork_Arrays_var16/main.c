#include "sequence.h"
#include "tests.h"
#include <stdio.h>

static void show_report(const int *arr, size_t n, int goal)
{
    if (!check_invariants(arr, n, MAX_CAPACITY, goal))
    {
        printf("Ошибка: нарушены инварианты массива!\n");
        return;
    }

    StepsStats stats = {0};
    if (calc_stats_single_pass(arr, n, &stats, NULL) == SEQ_OK)
    {
        printf("\n--- Характеристики (цель G = %d) ---\n", goal);
        printf("Сумма шагов:       %lld\n", stats.sum);
        printf("Среднее за день:   %.2f\n", stats.average);
        printf("Лучший день:       индекс [%zu] (день %zu), %d шагов\n",
               stats.best_day_idx, stats.best_day_idx + 1, stats.max_steps);
    }
    else
    {
        printf("\nМассив пуст: статистики не вычисляются.\n");
        return;
    }

    FilteredSteps filtered = {0};
    size_t first_idx = 0;
    int found = 0;
    filter_below_goal(arr, n, goal, &filtered, &first_idx, &found);
    if (found)
    {
        printf("Первый день ниже цели: индекс [%zu] (день %zu), %d шагов\n",
               first_idx, first_idx + 1, arr[first_idx]);
    }
    else
    {
        printf("Первый день ниже цели: отсутствует (цель выполнена каждый день).\n");
    }
    print_filtered(&filtered, "Дни ниже цели");
}

int main(void)
{
    /* Автотесты при старте (уровень 10) */
    run_all_tests();

    int steps[MAX_CAPACITY] = {0};
    int n_in = read_int_in_range("\nВведите количество дней n (1..100): ", 1, MAX_CAPACITY);
    size_t n = (size_t)n_in;

    for (size_t i = 0; i < n; ++i)
    {
        char prompt[64];
        snprintf(prompt, sizeof(prompt), "Шаги за день [%zu]: ", i);
        steps[i] = read_int_in_range(prompt, MIN_STEPS, MAX_STEPS);
    }

    int goal = read_int_in_range("Введите цель G (шагов в день): ", MIN_STEPS, MAX_STEPS);

    print_sequence(steps, n, "Исходная последовательность");
    show_report(steps, n, goal);

    /* Вставка пропущенного дня */
    int action = read_int_in_range("\nВыполнить вставку пропущенного дня? (1 - да, 0 - нет): ", 0, 1);
    if (action == 1)
    {
        int pos = read_int_in_range("Позиция вставки (0..n): ", 0, (int)n);
        int val = read_int_in_range("Количество шагов: ", MIN_STEPS, MAX_STEPS);
        int rc = insert_day(steps, &n, MAX_CAPACITY, (size_t)pos, val);
        if (rc == SEQ_OK)
        {
            print_sequence(steps, n, "После вставки");
            show_report(steps, n, goal);
        }
        else
        {
            printf("Вставка отклонена (код ошибки %d).\n", rc);
        }
    }

    /* Удаление сбоя трекера */
    if (n > 0)
    {
        action = read_int_in_range("\nВыполнить удаление сбоя трекера? (1 - да, 0 - нет): ", 0, 1);
        if (action == 1)
        {
            int pos = read_int_in_range("Позиция удаления (0..n-1): ", 0, (int)(n - 1));
            int rc = delete_day(steps, &n, (size_t)pos);
            if (rc == SEQ_OK)
            {
                print_sequence(steps, n, "После удаления");
                show_report(steps, n, goal);
            }
            else
            {
                printf("Удаление отклонено (код ошибки %d).\n", rc);
            }
        }
    }

    return 0;
}