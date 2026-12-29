/*
 * Сортировка естественным слиянием (Natural Merge Sort).
 * Принцип: в отличие от простого слияния, не режет данные на жесткие серии
 * 1, 2, 4..., а находит уже существующие неубывающие подпоследовательности
 * (естественные серии) и попарно их сливает. Повторяется, пока не останется
 * одна серия на весь массив.
 * Сложность: в лучшем случае O(n) (уже отсортированный массив — 1 серия),
 * в среднем и худшем O(n log n), память O(n) для вспомогательного буфера.
 * Сортировка устойчивая.
 * Когда применять: потоки и массивы с большими уже упорядоченными участками,
 * внешняя сортировка, когда важна устойчивость.
 */
#include <stddef.h>
#include <stdlib.h>

static size_t find_run_end(const int *arr, size_t n, size_t start)
{
    size_t end = start + 1;
    /* Идем вправо, пока сохраняется неубывающий порядок (<= сохраняет устойчивость) */
    while (end < n && arr[end - 1] <= arr[end])
    {
        ++end;
    }
    return end;
}

static void merge_two_runs(
    const int *src,
    int *dst,
    size_t left,
    size_t mid,
    size_t right)
{
    size_t i = left;
    size_t j = mid;
    size_t k = left;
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
    while (i < mid)
    {
        dst[k] = src[i];
        ++i;
        ++k;
    }
    while (j < right)
    {
        dst[k] = src[j];
        ++j;
        ++k;
    }
}

void merge_sort_natural(int *arr, size_t n)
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
    int *src = arr;
    int *dst = buf;
    int in_buf = 0;
    while (1)
    {
        size_t pos = 0;
        size_t runs = 0;
        /* Разбиваем текущий массив на естественные серии и сливаем их парами */
        while (pos < n)
        {
            size_t mid = find_run_end(src, n, pos);
            if (mid == n)
            {
                /* Хвостовая серия до конца: просто копируем остаток */
                for (size_t i = pos; i < n; ++i)
                {
                    dst[i] = src[i];
                }
                ++runs;
                break;
            }
            size_t right = find_run_end(src, n, mid);
            merge_two_runs(src, dst, pos, mid, right);
            ++runs;
            pos = right;
        }
        /* Если серия всего одна, сортировка завершена */
        if (runs <= 1)
        {
            if (in_buf)
            {
                for (size_t i = 0; i < n; ++i)
                {
                    arr[i] = dst[i];
                }
            }
            break;
        }
        /* Меняем ролями буферы для следующего прохода */
        int *tmp = src;
        src = dst;
        dst = tmp;
        in_buf = !in_buf;
    }
    free(buf);
}