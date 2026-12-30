#include "tests.h"
#include "sequence.h"
#include <assert.h>
#include <stdio.h>

static void test_normal_case(void)
{
    int arr[MAX_CAPACITY] = {8000, 12000, 5000, 10000, 12000};
    size_t n = 5;
    StepsStats stats = {0};
    FilteredSteps filtered = {0};
    size_t first_idx = 0;
    int found = 0;

    assert(calc_stats_single_pass(arr, n, &stats, NULL) == SEQ_OK);
    assert(stats.sum == 47000);
    assert(stats.max_steps == 12000);
    assert(stats.best_day_idx == 1); /* первый максимум */

    assert(filter_below_goal(arr, n, 10000, &filtered, &first_idx, &found) == SEQ_OK);
    assert(found == 1);
    assert(first_idx == 0);
    assert(filtered.count == 2);
    assert(filtered.orig_indices[0] == 0 && filtered.values[0] == 8000);
    assert(filtered.orig_indices[1] == 2 && filtered.values[1] == 5000);
}

static void test_all_meet_goal_and_single_element(void)
{
    int arr[MAX_CAPACITY] = {10000};
    size_t n = 1;
    StepsStats stats = {0};
    FilteredSteps filtered = {0};
    size_t first_idx = 0;
    int found = 1;

    assert(calc_stats_single_pass(arr, n, &stats, NULL) == SEQ_OK);
    assert(stats.sum == 10000 && stats.max_steps == 10000 && stats.best_day_idx == 0);

    assert(filter_below_goal(arr, n, 10000, &filtered, &first_idx, &found) == SEQ_OK);
    assert(found == 0 && filtered.count == 0);
}

static void test_insert_delete_boundaries_and_full(void)
{
    int arr[MAX_CAPACITY] = {0};
    size_t n = 0;

    /* Заполняем до MAX_CAPACITY */
    for (size_t i = 0; i < MAX_CAPACITY; ++i)
    {
        assert(insert_day(arr, &n, MAX_CAPACITY, i, (int)(i * 100)) == SEQ_OK);
    }
    assert(n == MAX_CAPACITY);
    /* Попытка вставки в полный массив */
    assert(insert_day(arr, &n, MAX_CAPACITY, 0, 500) == SEQ_ERR_FULL);
    /* Удаление первого и последнего */
    assert(delete_day(arr, &n, 0) == SEQ_OK);
    assert(delete_day(arr, &n, n - 1) == SEQ_OK);
    assert(n == MAX_CAPACITY - 2);
    /* Некорректный индекс */
    assert(delete_day(arr, &n, n) == SEQ_ERR_BOUNDS);
    assert(insert_day(arr, &n, MAX_CAPACITY, n + 1, 500) == SEQ_ERR_BOUNDS);
}

int run_all_tests(void)
{
    test_normal_case();
    test_all_meet_goal_and_single_element();
    test_insert_delete_boundaries_and_full();
    printf("[TESTS] Все автоматические тесты пройдены успешно!\n");
    return 0;
}