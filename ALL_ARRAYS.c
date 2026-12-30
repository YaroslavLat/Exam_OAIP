#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* 2. Максимальная длина массива через define в начале файла */
#define MAX_LEN 100

/* =========================================================================
 * 1. ИНИЦИАЛИЗАЦИЯ МАССИВА (шпаргалка)
 * ========================================================================= */
void demo_initialization(void)
{
    int a1[5] = {10, 20, 30, 40, 50};  /* Полная инициализация */
    int a2[]  = {1, 2, 3, 4};          /* Автоопределение размера (4) */
    int a3[5] = {1, 2};                /* Остальные элементы = 0: {1, 2, 0, 0, 0} */
    int a4[5] = {0};                   /* Все нули */
    int a5[5] = {[2] = 99, [4] = 42};  /* Именованная (designated) C99/C17 */

    /* Неизвестная логическая длина, но фиксированная вместимость MAX_LEN */
    int buf[MAX_LEN] = {0};
    size_t n = 0; /* Логический размер храним отдельно */
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)buf; (void)n;
}

/* =========================================================================
 * 3. СОРТИРОВКИ (включая qsort из stdlib.h)
 * ========================================================================= */
static int cmp_int_asc(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y); /* без переполнения */
}

void sort_stdlib_qsort(int *arr, size_t n)
{
    qsort(arr, n, sizeof(int), cmp_int_asc);
}

void sort_bubble(int *arr, size_t n)
{
    for (size_t i = 0; i + 1 < n; ++i)
    {
        int swapped = 0;
        for (size_t j = 0; j + 1 < n - i; ++j)
        {
            if (arr[j] > arr[j + 1])
            {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

void sort_selection(int *arr, size_t n)
{
    for (size_t i = 0; i + 1 < n; ++i)
    {
        size_t min_i = i;
        for (size_t j = i + 1; j < n; ++j)
        {
            if (arr[j] < arr[min_i]) min_i = j;
        }
        if (min_i != i)
        {
            int tmp = arr[i];
            arr[i] = arr[min_i];
            arr[min_i] = tmp;
        }
    }
}

void sort_insertion(int *arr, size_t n)
{
    for (size_t i = 1; i < n; ++i)
    {
        int key = arr[i];
        size_t j = i;
        while (j > 0 && arr[j - 1] > key)
        {
            arr[j] = arr[j - 1];
            --j;
        }
        arr[j] = key;
    }
}

/* =========================================================================
 * 4. 30 ФУНКЦИЙ, ЧТО МОЖНО СДЕЛАТЬ С МАССИВАМИ
 * ========================================================================= */

/* 1. Вставка по индексу */
int arr_insert_at(int *a, size_t *n, size_t cap, size_t idx, int val)
{
    if (*n >= cap || idx > *n) return 0;
    for (size_t i = *n; i > idx; --i) a[i] = a[i - 1];
    a[idx] = val;
    ++(*n);
    return 1;
}

/* 2. Добавить в конец */
int arr_push_back(int *a, size_t *n, size_t cap, int val)
{
    return arr_insert_at(a, n, cap, *n, val);
}

/* 3. Удалить последний и вернуть его */
int arr_pop_back(int *a, size_t *n, int *out)
{
    if (*n == 0) return 0;
    --(*n);
    if (out) *out = a[*n];
    return 1;
}

/* 4. Удаление по индексу */
int arr_erase_at(int *a, size_t *n, size_t idx)
{
    if (idx >= *n) return 0;
    for (size_t i = idx; i + 1 < *n; ++i) a[i] = a[i + 1];
    --(*n);
    return 1;
}

/* 5. Удалить все вхождения значения */
size_t arr_erase_all(int *a, size_t *n, int val)
{
    size_t w = 0, removed = 0;
    for (size_t r = 0; r < *n; ++r)
    {
        if (a[r] == val) ++removed;
        else a[w++] = a[r];
    }
    *n = w;
    return removed;
}

/* 6. Замена по индексу */
int arr_replace_at(int *a, size_t n, size_t idx, int new_val)
{
    if (idx >= n) return 0;
    a[idx] = new_val;
    return 1;
}

/* 7. Заменить все вхождения */
size_t arr_replace_all(int *a, size_t n, int old_val, int new_val)
{
    size_t cnt = 0;
    for (size_t i = 0; i < n; ++i)
        if (a[i] == old_val) { a[i] = new_val; ++cnt; }
    return cnt;
}

/* 8. Поменять местами два элемента */
void arr_swap(int *a, size_t n, size_t i, size_t j)
{
    if (i >= n || j >= n) return;
    int t = a[i]; a[i] = a[j]; a[j] = t;
}

/* 9. Заполнить диапазон [start; end) значением */
void arr_fill_range(int *a, size_t n, size_t start, size_t end, int val)
{
    if (end > n) end = n;
    for (size_t i = start; i < end; ++i) a[i] = val;
}

/* 10. Сдвиг вправо на k позиций (хвост заполняется нулями) */
void arr_shift_right(int *a, size_t n, size_t k)
{
    if (k >= n) { arr_fill_range(a, n, 0, n, 0); return; }
    for (size_t i = n; i > k; --i) a[i - 1] = a[i - 1 - k];
    for (size_t i = 0; i < k; ++i) a[i] = 0;
}

/* 11. Сдвиг влево на k позиций (хвост заполняется нулями) */
void arr_shift_left(int *a, size_t n, size_t k)
{
    if (k >= n) { arr_fill_range(a, n, 0, n, 0); return; }
    for (size_t i = 0; i + k < n; ++i) a[i] = a[i + k];
    for (size_t i = n - k; i < n; ++i) a[i] = 0;
}

/* 12. Разворот массива на месте */
void arr_reverse(int *a, size_t n)
{
    for (size_t i = 0; i < n / 2; ++i) arr_swap(a, n, i, n - 1 - i);
}

/* 13. Циклический сдвиг влево на k */
void arr_rotate_left(int *a, size_t n, size_t k)
{
    if (n == 0) return;
    k %= n;
    arr_reverse(a, k);
    arr_reverse(a + k, n - k);
    arr_reverse(a, n);
}

/* 14. Циклический сдвиг вправо на k */
void arr_rotate_right(int *a, size_t n, size_t k)
{
    if (n == 0) return;
    k %= n;
    arr_rotate_left(a, n, n - k);
}

/* 15. Удаление соседних дубликатов */
void arr_dedup_adjacent(int *a, size_t *n)
{
    if (*n < 2) return;
    size_t w = 1;
    for (size_t r = 1; r < *n; ++r)
        if (a[r] != a[w - 1]) a[w++] = a[r];
    *n = w;
}

/* 16. Оставить элементы по предикату */
void arr_compact_if(int *a, size_t *n, int (*keep)(int))
{
    size_t w = 0;
    for (size_t r = 0; r < *n; ++r)
        if (keep(a[r])) a[w++] = a[r];
    *n = w;
}

/* 17. Поиск первого вхождения */
int arr_find_first(const int *a, size_t n, int target, size_t *idx)
{
    for (size_t i = 0; i < n; ++i)
        if (a[i] == target) { *idx = i; return 1; }
    return 0;
}

/* 18. Поиск последнего вхождения */
int arr_find_last(const int *a, size_t n, int target, size_t *idx)
{
    for (size_t i = n; i > 0; --i)
        if (a[i - 1] == target) { *idx = i - 1; return 1; }
    return 0;
}

/* 19. Бинарный поиск в отсортированном массиве */
int arr_binary_search(const int *a, size_t n, int target, size_t *idx)
{
    size_t l = 0, r = n;
    while (l < r)
    {
        size_t m = l + (r - l) / 2;
        if (a[m] == target) { *idx = m; return 1; }
        if (a[m] < target) l = m + 1;
        else r = m;
    }
    return 0;
}

/* 20. Подсчёт числа вхождений */
size_t arr_count(const int *a, size_t n, int target)
{
    size_t c = 0;
    for (size_t i = 0; i < n; ++i) if (a[i] == target) ++c;
    return c;
}

/* 21. Проверка, отсортирован ли по возрастанию */
int arr_is_sorted_asc(const int *a, size_t n)
{
    for (size_t i = 1; i < n; ++i) if (a[i] < a[i - 1]) return 0;
    return 1;
}

/* 22. Проверка равенства двух массивов */
int arr_equals(const int *a, size_t na, const int *b, size_t nb)
{
    if (na != nb) return 0;
    for (size_t i = 0; i < na; ++i) if (a[i] != b[i]) return 0;
    return 1;
}

/* 23. Сумма элементов */
long long arr_sum(const int *a, size_t n)
{
    long long s = 0;
    for (size_t i = 0; i < n; ++i) s += a[i];
    return s;
}

/* 24. Индексы минимума и максимума */
void arr_minmax_idx(const int *a, size_t n, size_t *min_i, size_t *max_i)
{
    if (n == 0) return;
    *min_i = 0; *max_i = 0;
    for (size_t i = 1; i < n; ++i)
    {
        if (a[i] < a[*min_i]) *min_i = i;
        if (a[i] > a[*max_i]) *max_i = i;
    }
}

/* 25. Копирование диапазона [start; end) */
size_t arr_copy_range(const int *src, size_t n, size_t start, size_t end, int *dst, size_t cap)
{
    if (end > n) end = n;
    size_t w = 0;
    for (size_t i = start; i < end && w < cap; ++i) dst[w++] = src[i];
    return w;
}

/* 26. Фильтрация чётных в отдельный массив */
size_t arr_filter_even(const int *src, size_t n, int *dst, size_t cap)
{
    size_t w = 0;
    for (size_t i = 0; i < n && w < cap; ++i)
        if (src[i] % 2 == 0) dst[w++] = src[i];
    return w;
}

/* 27. Разбиение: сначала чётные, потом нечётные (на месте) */
size_t arr_partition_even_first(int *a, size_t n)
{
    size_t w = 0;
    for (size_t i = 0; i < n; ++i)
        if (a[i] % 2 == 0) arr_swap(a, n, i, w++);
    return w;
}

/* 28. Слияние двух отсортированных массивов */
size_t arr_merge_sorted(const int *a, size_t na, const int *b, size_t nb, int *dst, size_t cap)
{
    size_t i = 0, j = 0, w = 0;
    while (i < na && j < nb && w < cap)
        dst[w++] = (a[i] <= b[j]) ? a[i++] : b[j++];
    while (i < na && w < cap) dst[w++] = a[i++];
    while (j < nb && w < cap) dst[w++] = b[j++];
    return w;
}

/* 29. Пересечение двух отсортированных массивов */
size_t arr_intersect_sorted(const int *a, size_t na, const int *b, size_t nb, int *dst, size_t cap)
{
    size_t i = 0, j = 0, w = 0;
    while (i < na && j < nb && w < cap)
    {
        if (a[i] < b[j]) ++i;
        else if (b[j] < a[i]) ++j;
        else { dst[w++] = a[i++]; ++j; }
    }
    return w;
}

/* 30. Префиксные суммы */
void arr_prefix_sums(const int *src, size_t n, long long *dst)
{
    long long acc = 0;
    for (size_t i = 0; i < n; ++i)
    {
        acc += src[i];
        dst[i] = acc;
    }
}