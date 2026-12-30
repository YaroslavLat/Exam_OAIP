#include "sequence.h"
#include <stdio.h>

int main(void)
{
    int arr[MAX_CAPACITY];
    size_t sizes[] = {1, 10, 50, 100};
    size_t count = sizeof(sizes) / sizeof(sizes[0]);

    for (size_t i = 0; i < MAX_CAPACITY; ++i)
    {
        arr[i] = (int)((i + 1) * 350);
    }

    printf("Эксперимент (Вариант 16): многопроходный vs однопроходный расчёт\n");
    printf("-----------------------------------------------------------------\n");
    printf("%-8s | %-18s | %-18s | %-10s\n", "n", "Многопроходный", "Однопроходный", "Экономия");
    printf("-----------------------------------------------------------------\n");

    for (size_t k = 0; k < count; ++k)
    {
        size_t n = sizes[k];
        StepsStats s1 = {0}, s2 = {0};
        size_t v_multi = 0, v_single = 0;

        calc_stats_multi_pass(arr, n, &s1, &v_multi);
        calc_stats_single_pass(arr, n, &s2, &v_single);

        printf("%-8zu | %-18zu | %-18zu | %-10zu\n",
               n, v_multi, v_single, v_multi - v_single);
    }
    return 0;
}