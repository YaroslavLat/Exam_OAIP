/*
 * Сортировка простым слиянием (Simple / Direct Merge Sort).
 * Принцип: последовательность разбивается на серии длины 1, затем попарно
 * сливаются соседние серии в серии длины 2, 4, 8 и так далее, пока вся
 * последовательность не станет единым отсортированным прогоном.
 * Сложность: O(n log n) в лучшем, среднем и худшем случаях, память O(n)
 * для вспомогательного буфера. Сортировка устойчивая.
 * Когда применять: сортировка массивов и последовательностей, когда нужна
 * гарантированная O(n log n) и устойчивость, а дополнительная память допустима.
 */
#include <stddef.h>
#include <stdlib.h>

static void merge_runs(
    const int *src,
    int *dst,
    size_t left,
    size_t mid,
    size_t right)
{
    size_t i = left;
    size_t j = mid;
    size_t k = left;
    /* Сливаем две отсортированные серии [left..mid) и [mid..right) в буфер dst */
    while (i < mid && j < right)
    {
        if (src[i] <= src[j])
        {
            dst[k] = src[i];
            ++i;
        }
        else
        {
            dst[k] = src[j];
            ++j;
        }
        ++k;
    }
    /* Дописываем остаток левой серии, если он остался */
    while (i < mid)
    {
        dst[k] = src[i];
        ++i;
        ++k;
    }
    /* Дописываем остаток правой серии, если он остался */
    while (j < right)
    {
        dst[k] = src[j];
        ++j;
        ++k;
    }
}

void merge_sort_simple(int *arr, size_t n)
{
    if (!arr || n < 2)
    {
        return;
    }
    int *buf = (int *)malloc(n * sizeof(int));
    if (!buf)
    {
        return;
    }
    const int *src = arr;
    int *dst = buf;
    /* На каждом шаге удваиваем длину сливаемых серий: 1, 2, 4, 8... */
    for (size_t run = 1; run < n; run *= 2)
    {
        for (size_t left = 0; left < n; left += 2 * run)
        {
            size_t mid = left + run;
            if (mid > n)
            {
                mid = n;
            }
            size_t right = left + 2 * run;
            if (right > n)
            {
                right = n;
            }
            merge_runs(src, dst, left, mid, right);
        }
        /* Меняем ролями исходный массив и буфер, чтобы избежать лишнего копирования */
        const int *tmp_src = src;
        src = dst;
        dst = (int *)tmp_src;
    }
    /* Если итоговый результат оказался в буфере, копируем обратно в arr */
    if (src != arr)
    {
        for (size_t i = 0; i < n; ++i)
        {
            arr[i] = src[i];
        }
    }
    free(buf);
}