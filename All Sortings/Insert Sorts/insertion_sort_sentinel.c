/*
 * Сортировка вставками с барьерным элементом (Sentinel Insertion Sort).
 * Принцип: минимум массива ставится в arr[0] как барьер, чтобы во внутреннем
 * цикле сдвига убрать проверку границы j > 0 и сократить число сравнений.
 * Сложность: O(n^2) в среднем и худшем случае, O(n) на почти отсортированных данных,
 * память O(1).
 * Когда применять: малые и почти отсортированные массивы, когда важна экономия
 * проверок в горячем цикле.
 */
#include <stddef.h>

void insertion_sort_sentinel(int *arr, size_t n)
{
    if (!arr || n < 2)
    {
        return;
    }
    size_t min_idx = 0;
    for (size_t i = 1; i < n; ++i)
    {
        if (arr[i] < arr[min_idx])
        {
            min_idx = i;
        }
    }
    /* Барьер: гарантирует остановку цикла сдвига без проверки индекса */
    if (min_idx != 0)
    {
        int tmp = arr[0];
        arr[0] = arr[min_idx];
        arr[min_idx] = tmp;
    }
    for (size_t i = 2; i < n; ++i)
    {
        int key = arr[i];
        size_t j = i;
        while (arr[j - 1] > key)
        {
            arr[j] = arr[j - 1];
            --j;
        }
        arr[j] = key;
    }
}