/*
 * Данная лабораторная работа была удалена с ноутбука, восстановлена и написана
 * с нуля с помощью Gemini. Да, здесь везде вайб-код, но зато можно быстро
 * сориентироваться. Оригинальный код ЛР был удален. ЛР была защищена на 8 из 10,
 * группа 651001.
 *
 * Автономный файл-шпаргалка для работы со статическими массивами на C17
 * (в стиле алгоритмов без внешних заголовков проекта).
 *
 * Принцип: операции работают с парой (указатель на буфер, логический размер)
 * и при необходимости с физической вместимостью cap, проверяя границы и NULL.
 * Сложность: от O(1) (push/pop/замена) до O(n) (сдвиги, поиск, фильтрация)
 * и O(n log n) / O(n^2) (сортировки и бинарный поиск).
 * Когда применять: шпаргалка к экзамену и защите ЛР на статических массивах
 * без malloc/free, struct и enum.


//Что тут писал геминай я вообще не ебу, поэтому используйте внимательно! Рекомендую именно отрывки кода или код для бытсрого анализа
//а потом самостоятельно написать

//фадеева за такое бы трахнула 🤗🤩😛

 */
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

/* Коды возврата операций */
#define ARR_OK 0
#define ARR_ERR_NULL 1
#define ARR_ERR_BOUNDS 2
#define ARR_ERR_FULL 3
#define ARR_ERR_EMPTY 4
#define ARR_ERR_OVERFLOW 5

/* Типы указателей на функции для предикатов, преобразований и компараторов */
typedef int (*arr_cmp_fn)(const void *, const void *);
typedef int (*arr_pred_fn)(int);
typedef int (*arr_unary_fn)(int);
typedef int (*arr_binary_fn)(int, int);
typedef void (*arr_visit_fn)(size_t, int);

/* Разворачивает отрезок [left; right] включительно (используется в поворотах) */
static void arr_reverse_subrange(int *arr, size_t left, size_t right)
{
    while (left < right)
    {
        int tmp = arr[left];
        arr[left] = arr[right];
        arr[right] = tmp;
        ++left;
        --right;
    }
}

/* Компаратор для qsort: по возрастанию (без переполнения int) */
static int arr_cmp_int_asc(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

/* Компаратор для qsort: по убыванию (без переполнения int) */
static int arr_cmp_int_desc(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x < y) - (x > y);
}

/* Вставка, удаление, редактирование и сдвиги */

/* Вставляет value в index (0..size) со сдвигом хвоста вправо */
int arr_insert_at(int *arr, size_t *size, size_t cap, size_t index, int value)
{
    if (!arr || !size)
    {
        return ARR_ERR_NULL;
    }
    if (*size >= cap)
    {
        return ARR_ERR_FULL;
    }
    if (index > *size)
    {
        return ARR_ERR_BOUNDS;
    }
    /* Сдвигаем справа налево, чтобы не затереть элементы */
    for (size_t i = *size; i > index; --i)
    {
        arr[i] = arr[i - 1];
    }
    arr[index] = value;
    ++(*size);
    return ARR_OK;
}

/* Добавляет элемент в конец логического массива */
int arr_push_back(int *arr, size_t *size, size_t cap, int value)
{
    if (!size)
    {
        return ARR_ERR_NULL;
    }
    return arr_insert_at(arr, size, cap, *size, value);
}

/* Удаляет последний элемент и опционально возвращает его через out_value */
int arr_pop_back(int *arr, size_t *size, int *out_value)
{
    if (!arr || !size)
    {
        return ARR_ERR_NULL;
    }
    if (*size == 0)
    {
        return ARR_ERR_EMPTY;
    }
    --(*size);
    if (out_value)
    {
        *out_value = arr[*size];
    }
    return ARR_OK;
}

/* Удаляет элемент по индексу (0..size-1) со сдвигом остатка влево */
int arr_erase_at(int *arr, size_t *size, size_t index)
{
    if (!arr || !size)
    {
        return ARR_ERR_NULL;
    }
    if (index >= *size)
    {
        return ARR_ERR_BOUNDS;
    }
    /* Сдвигаем слева направо, закрывая «дыру» */
    for (size_t i = index; i + 1 < *size; ++i)
    {
        arr[i] = arr[i + 1];
    }
    --(*size);
    return ARR_OK;
}

/* Удаляет все вхождения value за один проход (два указателя: read/write) */
int arr_erase_all_value(int *arr, size_t *size, int value, size_t *removed_count)
{
    if (!arr || !size)
    {
        return ARR_ERR_NULL;
    }
    size_t write = 0;
    size_t removed = 0;
    for (size_t read = 0; read < *size; ++read)
    {
        if (arr[read] == value)
        {
            ++removed;
        }
        else
        {
            arr[write++] = arr[read];
        }
    }
    *size = write;
    if (removed_count)
    {
        *removed_count = removed;
    }
    return ARR_OK;
}

/* Заменяет элемент по индексу, опционально сохраняя старое значение */
int arr_replace_at(int *arr, size_t size, size_t index, int new_value, int *old_value)
{
    if (!arr)
    {
        return ARR_ERR_NULL;
    }
    if (index >= size)
    {
        return ARR_ERR_BOUNDS;
    }
    if (old_value)
    {
        *old_value = arr[index];
    }
    arr[index] = new_value;
    return ARR_OK;
}

/* Заменяет все вхождения target на replacement */
int arr_replace_all(int *arr, size_t size, int target, int replacement, size_t *replaced_count)
{
    if (!arr)
    {
        return ARR_ERR_NULL;
    }
    size_t count = 0;
    for (size_t i = 0; i < size; ++i)
    {
        if (arr[i] == target)
        {
            arr[i] = replacement;
            ++count;
        }
    }
    if (replaced_count)
    {
        *replaced_count = count;
    }
    return ARR_OK;
}

/* Заменяет все элементы, удовлетворяющие предикату pred */
int arr_replace_if(int *arr, size_t size, arr_pred_fn pred, int replacement, size_t *replaced_count)
{
    if (!arr || !pred)
    {
        return ARR_ERR_NULL;
    }
    size_t count = 0;
    for (size_t i = 0; i < size; ++i)
    {
        if (pred(arr[i]))
        {
            arr[i] = replacement;
            ++count;
        }
    }
    if (replaced_count)
    {
        *replaced_count = count;
    }
    return ARR_OK;
}

/* Меняет местами два элемента массива */
int arr_swap_elements(int *arr, size_t size, size_t i, size_t j)
{
    if (!arr)
    {
        return ARR_ERR_NULL;
    }
    if (i >= size || j >= size)
    {
        return ARR_ERR_BOUNDS;
    }
    if (i != j)
    {
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }
    return ARR_OK;
}

/* Меняет местами отрезки длины len в массивах a и b (аналог swap_ranges) */
int arr_swap_ranges(int *a, size_t size_a, size_t start_a, int *b, size_t size_b, size_t start_b, size_t len)
{
    if (!a || !b)
    {
        return ARR_ERR_NULL;
    }
    /* Вычитание защищает от переполнения при проверке границ */
    if (start_a > size_a || start_b > size_b || len > size_a - start_a || len > size_b - start_b)
    {
        return ARR_ERR_BOUNDS;
    }
    for (size_t i = 0; i < len; ++i)
    {
        int tmp = a[start_a + i];
        a[start_a + i] = b[start_b + i];
        b[start_b + i] = tmp;
    }
    return ARR_OK;
}

/* Заполняет весь логический массив значением value */
int arr_fill(int *arr, size_t size, int value)
{
    if (!arr && size > 0)
    {
        return ARR_ERR_NULL;
    }
    for (size_t i = 0; i < size; ++i)
    {
        arr[i] = value;
    }
    return ARR_OK;
}

/* Заполняет полуинтервал [start; end) значением value */
int arr_set_range(int *arr, size_t size, size_t start, size_t end, int value)
{
    if (!arr)
    {
        return ARR_ERR_NULL;
    }
    if (start > end || end > size)
    {
        return ARR_ERR_BOUNDS;
    }
    for (size_t i = start; i < end; ++i)
    {
        arr[i] = value;
    }
    return ARR_OK;
}

/* Заполняет массив возрастающей последовательностью (аналог std::iota) */
int arr_iota(int *arr, size_t cap, size_t count, int start_value, size_t *out_size)
{
    if (!arr && count > 0)
    {
        return ARR_ERR_NULL;
    }
    if (count > cap)
    {
        return ARR_ERR_FULL;
    }
    int cur = start_value;
    for (size_t i = 0; i < count; ++i)
    {
        arr[i] = cur;
        /* Защита от UB при инкременте INT_MAX */
        if (cur < INT_MAX)
        {
            ++cur;
        }
    }
    if (out_size)
    {
        *out_size = count;
    }
    return ARR_OK;
}

/* Ограничивает все элементы диапазоном [min_val; max_val] (clamp) */
int arr_clamp_range(int *arr, size_t size, int min_val, int max_val, size_t *clamped_count)
{
    if (!arr && size > 0)
    {
        return ARR_ERR_NULL;
    }
    if (min_val > max_val)
    {
        return ARR_ERR_BOUNDS;
    }
    size_t count = 0;
    for (size_t i = 0; i < size; ++i)
    {
        if (arr[i] < min_val)
        {
            arr[i] = min_val;
            ++count;
        }
        else if (arr[i] > max_val)
        {
            arr[i] = max_val;
            ++count;
        }
    }
    if (clamped_count)
    {
        *clamped_count = count;
    }
    return ARR_OK;
}

/* Сдвигает массив вправо на k элементов, заполняя начало нулями */
int arr_shift_right(int *arr, size_t *size, size_t cap, size_t k)
{
    if (!arr || !size)
    {
        return ARR_ERR_NULL;
    }
    if (k == 0)
    {
        return ARR_OK;
    }
    if (*size > cap || k > cap - *size)
    {
        return ARR_ERR_FULL;
    }
    size_t old_size = *size;
    for (size_t i = old_size; i > 0; --i)
    {
        arr[i - 1 + k] = arr[i - 1];
    }
    for (size_t i = 0; i < k; ++i)
    {
        arr[i] = 0;
    }
    *size = old_size + k;
    return ARR_OK;
}

/* Сдвигает массив влево на k элементов, уменьшая логический размер */
int arr_shift_left(int *arr, size_t *size, size_t k)
{
    if (!arr || !size)
    {
        return ARR_ERR_NULL;
    }
    if (k > *size)
    {
        return ARR_ERR_BOUNDS;
    }
    for (size_t i = 0; i < *size - k; ++i)
    {
        arr[i] = arr[i + k];
    }
    *size -= k;
    return ARR_OK;
}

/* Разворачивает массив на месте */
int arr_reverse(int *arr, size_t size)
{
    if (!arr && size > 0)
    {
        return ARR_ERR_NULL;
    }
    if (size < 2)
    {
        return ARR_OK;
    }
    arr_reverse_subrange(arr, 0, size - 1);
    return ARR_OK;
}

/* Циклический сдвиг влево на k за O(n) и O(1) памяти (алгоритм трёх реверсов) */
int arr_rotate_left(int *arr, size_t size, size_t k)
{
    if (!arr && size > 0)
    {
        return ARR_ERR_NULL;
    }
    if (size < 2)
    {
        return ARR_OK;
    }
    size_t shift = k % size;
    if (shift == 0)
    {
        return ARR_OK;
    }
    arr_reverse_subrange(arr, 0, shift - 1);
    arr_reverse_subrange(arr, shift, size - 1);
    arr_reverse_subrange(arr, 0, size - 1);
    return ARR_OK;
}

/* Циклический сдвиг вправо на k через эквивалентный сдвиг влево */
int arr_rotate_right(int *arr, size_t size, size_t k)
{
    if (!arr && size > 0)
    {
        return ARR_ERR_NULL;
    }
    if (size < 2)
    {
        return ARR_OK;
    }
    size_t shift = k % size;
    if (shift == 0)
    {
        return ARR_OK;
    }
    return arr_rotate_left(arr, size, size - shift);
}

/* Удаляет подряд идущие дубликаты на месте (аналог std::unique) */
int arr_dedup_adjacent(int *arr, size_t *size)
{
    if (!arr || !size)
    {
        return ARR_ERR_NULL;
    }
    if (*size == 0)
    {
        return ARR_OK;
    }
    size_t write = 1;
    for (size_t read = 1; read < *size; ++read)
    {
        if (arr[read] != arr[write - 1])
        {
            arr[write++] = arr[read];
        }
    }
    *size = write;
    return ARR_OK;
}

/* Оставляет на месте только элементы, для которых keep(x) != 0 */
int arr_compact_predicate(int *arr, size_t *size, arr_pred_fn keep)
{
    if (!arr || !size || !keep)
    {
        return ARR_ERR_NULL;
    }
    size_t write = 0;
    for (size_t read = 0; read < *size; ++read)
    {
        if (keep(arr[read]))
        {
            arr[write++] = arr[read];
        }
    }
    *size = write;
    return ARR_OK;
}

/* Обход, преобразование и проверки */

/* Вызывает visit(index, value) для каждого элемента */
int arr_for_each(const int *arr, size_t size, arr_visit_fn visit)
{
    if (!visit || (!arr && size > 0))
    {
        return ARR_ERR_NULL;
    }
    for (size_t i = 0; i < size; ++i)
    {
        visit(i, arr[i]);
    }
    return ARR_OK;
}

/* Применяет унарную операцию op к каждому элементу в выходной буфер */
int arr_transform(const int *src, size_t size, int *dst, size_t dst_cap, arr_unary_fn op)
{
    if (!op || (!src && size > 0) || (!dst && size > 0))
    {
        return ARR_ERR_NULL;
    }
    if (size > dst_cap)
    {
        return ARR_ERR_FULL;
    }
    for (size_t i = 0; i < size; ++i)
    {
        dst[i] = op(src[i]);
    }
    return ARR_OK;
}

/* Поэлементно применяет бинарную операцию op к массивам a и b */
int arr_transform_binary(
    const int *a,
    const int *b,
    size_t size,
    int *dst,
    size_t dst_cap,
    arr_binary_fn op)
{
    if (!op || (!a && size > 0) || (!b && size > 0) || (!dst && size > 0))
    {
        return ARR_ERR_NULL;
    }
    if (size > dst_cap)
    {
        return ARR_ERR_FULL;
    }
    for (size_t i = 0; i < size; ++i)
    {
        dst[i] = op(a[i], b[i]);
    }
    return ARR_OK;
}

/* Возвращает 1, если все элементы удовлетворяют pred (vacuous truth для пустого) */
int arr_all_of(const int *arr, size_t size, arr_pred_fn pred)
{
    if (!pred || (!arr && size > 0))
    {
        return 0;
    }
    for (size_t i = 0; i < size; ++i)
    {
        if (!pred(arr[i]))
        {
            return 0;
        }
    }
    return 1;
}

/* Возвращает 1, если хотя бы один элемент удовлетворяет pred */
int arr_any_of(const int *arr, size_t size, arr_pred_fn pred)
{
    if (!pred || (!arr && size > 0))
    {
        return 0;
    }
    for (size_t i = 0; i < size; ++i)
    {
        if (pred(arr[i]))
        {
            return 1;
        }
    }
    return 0;
}

/* Возвращает 1, если ни один элемент не удовлетворяет pred */
int arr_none_of(const int *arr, size_t size, arr_pred_fn pred)
{
    return !arr_any_of(arr, size, pred);
}

/* Поиск, границы и сравнения */

/* Ищет первое вхождение target */
int arr_find_first(const int *arr, size_t size, int target, size_t *out_index)
{
    if (!arr || !out_index)
    {
        return 0;
    }
    for (size_t i = 0; i < size; ++i)
    {
        if (arr[i] == target)
        {
            *out_index = i;
            return 1;
        }
    }
    return 0;
}

/* Ищет последнее вхождение target (проход с конца) */
int arr_find_last(const int *arr, size_t size, int target, size_t *out_index)
{
    if (!arr || !out_index)
    {
        return 0;
    }
    for (size_t i = size; i > 0; --i)
    {
        if (arr[i - 1] == target)
        {
            *out_index = i - 1;
            return 1;
        }
    }
    return 0;
}

/* Ищет первый элемент, удовлетворяющий pred */
int arr_find_if(const int *arr, size_t size, arr_pred_fn pred, size_t *out_index)
{
    if (!arr || !pred || !out_index)
    {
        return 0;
    }
    for (size_t i = 0; i < size; ++i)
    {
        if (pred(arr[i]))
        {
            *out_index = i;
            return 1;
        }
    }
    return 0;
}

/* Ищет первый элемент, НЕ удовлетворяющий pred */
int arr_find_if_not(const int *arr, size_t size, arr_pred_fn pred, size_t *out_index)
{
    if (!arr || !pred || !out_index)
    {
        return 0;
    }
    for (size_t i = 0; i < size; ++i)
    {
        if (!pred(arr[i]))
        {
            *out_index = i;
            return 1;
        }
    }
    return 0;
}

/* Подсчитывает число вхождений target */
size_t arr_count_value(const int *arr, size_t size, int target)
{
    if (!arr)
    {
        return 0;
    }
    size_t count = 0;
    for (size_t i = 0; i < size; ++i)
    {
        if (arr[i] == target)
        {
            ++count;
        }
    }
    return count;
}

/* Подсчитывает элементы, удовлетворяющие pred */
size_t arr_count_if(const int *arr, size_t size, arr_pred_fn pred)
{
    if (!arr || !pred)
    {
        return 0;
    }
    size_t count = 0;
    for (size_t i = 0; i < size; ++i)
    {
        if (pred(arr[i]))
        {
            ++count;
        }
    }
    return count;
}

/* Нижняя граница в отсортированном массиве: первый индекс с arr[i] >= target */
int arr_lower_bound(const int *arr, size_t size, int target, size_t *out_index)
{
    if (!arr || !out_index)
    {
        return 0;
    }
    size_t left = 0;
    size_t right = size;
    while (left < right)
    {
        size_t mid = left + (right - left) / 2;
        if (arr[mid] < target)
        {
            left = mid + 1;
        }
        else
        {
            right = mid;
        }
    }
    *out_index = left;
    return 1;
}

/* Верхняя граница в отсортированном массиве: первый индекс с arr[i] > target */
int arr_upper_bound(const int *arr, size_t size, int target, size_t *out_index)
{
    if (!arr || !out_index)
    {
        return 0;
    }
    size_t left = 0;
    size_t right = size;
    while (left < right)
    {
        size_t mid = left + (right - left) / 2;
        if (arr[mid] <= target)
        {
            left = mid + 1;
        }
        else
        {
            right = mid;
        }
    }
    *out_index = left;
    return 1;
}

/* Бинарный поиск в отсортированном массиве с возвратом индекса первого совпадения */
int arr_binary_search(const int *arr, size_t size, int target, size_t *out_index)
{
    size_t idx = 0;
    if (!arr_lower_bound(arr, size, target, &idx))
    {
        return 0;
    }
    if (idx < size && arr[idx] == target)
    {
        if (out_index)
        {
            *out_index = idx;
        }
        return 1;
    }
    return 0;
}

/* Проверяет неубывание элементов */
int arr_is_sorted_asc(const int *arr, size_t size)
{
    if (!arr && size > 0)
    {
        return 0;
    }
    for (size_t i = 1; i < size; ++i)
    {
        if (arr[i - 1] > arr[i])
        {
            return 0;
        }
    }
    return 1;
}

/* Проверяет невозрастание элементов */
int arr_is_sorted_desc(const int *arr, size_t size)
{
    if (!arr && size > 0)
    {
        return 0;
    }
    for (size_t i = 1; i < size; ++i)
    {
        if (arr[i - 1] < arr[i])
        {
            return 0;
        }
    }
    return 1;
}

/* Проверяет наличие соседних дубликатов (в отсортированном — любых дубликатов) */
int arr_has_duplicates_sorted(const int *arr, size_t size)
{
    if (!arr || size < 2)
    {
        return 0;
    }
    for (size_t i = 1; i < size; ++i)
    {
        if (arr[i - 1] == arr[i])
        {
            return 1;
        }
    }
    return 0;
}

/* Поэлементное сравнение двух массивов на равенство */
int arr_equals(const int *a, size_t size_a, const int *b, size_t size_b)
{
    if (size_a != size_b)
    {
        return 0;
    }
    if ((!a && size_a > 0) || (!b && size_b > 0))
    {
        return 0;
    }
    for (size_t i = 0; i < size_a; ++i)
    {
        if (a[i] != b[i])
        {
            return 0;
        }
    }
    return 1;
}

/* Находит первый индекс расхождения двух массивов (аналог std::mismatch) */
int arr_mismatch(const int *a, size_t size_a, const int *b, size_t size_b, size_t *out_index)
{
    if ((!a && size_a > 0) || (!b && size_b > 0))
    {
        return 0;
    }
    size_t min_len = size_a < size_b ? size_a : size_b;
    for (size_t i = 0; i < min_len; ++i)
    {
        if (a[i] != b[i])
        {
            if (out_index)
            {
                *out_index = i;
            }
            return 1;
        }
    }
    if (size_a != size_b)
    {
        if (out_index)
        {
            *out_index = min_len;
        }
        return 1;
    }
    return 0;
}

/* Агрегация, копирование, разбиение и множества */

/* Сумма элементов с проверкой переполнения long long */
int arr_sum_checked(const int *arr, size_t size, long long *out_sum)
{
    if (!out_sum || (!arr && size > 0))
    {
        return ARR_ERR_NULL;
    }
    long long sum = 0;
    for (size_t i = 0; i < size; ++i)
    {
        long long val = (long long)arr[i];
        if (val > 0 && sum > LLONG_MAX - val)
        {
            return ARR_ERR_OVERFLOW;
        }
        if (val < 0 && sum < LLONG_MIN - val)
        {
            return ARR_ERR_OVERFLOW;
        }
        sum += val;
    }
    *out_sum = sum;
    return ARR_OK;
}

/* Индексы минимума и максимума; prefer_last выбирает первое или последнее вхождение */
int arr_minmax_indices(const int *arr, size_t size, size_t *min_idx, size_t *max_idx, int prefer_last)
{
    if (!arr || !min_idx || !max_idx)
    {
        return ARR_ERR_NULL;
    }
    if (size == 0)
    {
        return ARR_ERR_EMPTY;
    }
    size_t cur_min = 0;
    size_t cur_max = 0;
    for (size_t i = 1; i < size; ++i)
    {
        if (prefer_last)
        {
            if (arr[i] <= arr[cur_min])
            {
                cur_min = i;
            }
            if (arr[i] >= arr[cur_max])
            {
                cur_max = i;
            }
        }
        else
        {
            if (arr[i] < arr[cur_min])
            {
                cur_min = i;
            }
            if (arr[i] > arr[cur_max])
            {
                cur_max = i;
            }
        }
    }
    *min_idx = cur_min;
    *max_idx = cur_max;
    return ARR_OK;
}

/* Строит массив префиксных сумм (аналог partial_sum) */
int arr_prefix_sums(const int *src, size_t size, long long *dst, size_t dst_cap)
{
    if ((!src && size > 0) || (!dst && size > 0))
    {
        return ARR_ERR_NULL;
    }
    if (size > dst_cap)
    {
        return ARR_ERR_FULL;
    }
    long long acc = 0;
    for (size_t i = 0; i < size; ++i)
    {
        acc += src[i];
        dst[i] = acc;
    }
    return ARR_OK;
}

/* Строит массив разностей соседних элементов (аналог adjacent_difference) */
int arr_adjacent_difference(const int *src, size_t size, int *dst, size_t dst_cap)
{
    if (size == 0)
    {
        return ARR_OK;
    }
    if (!src || !dst)
    {
        return ARR_ERR_NULL;
    }
    if (size > dst_cap)
    {
        return ARR_ERR_FULL;
    }
    dst[0] = src[0];
    for (size_t i = 1; i < size; ++i)
    {
        dst[i] = src[i] - src[i - 1];
    }
    return ARR_OK;
}

/* Скалярное произведение двух массивов (аналог inner_product) */
int arr_inner_product(const int *a, const int *b, size_t size, long long *out_product)
{
    if (!out_product || (!a && size > 0) || (!b && size > 0))
    {
        return ARR_ERR_NULL;
    }
    long long acc = 0;
    for (size_t i = 0; i < size; ++i)
    {
        acc += (long long)a[i] * (long long)b[i];
    }
    *out_product = acc;
    return ARR_OK;
}

/* Максимальная сумма скользящего окна длины k за O(n) */
int arr_sliding_max_sum(const int *arr, size_t size, size_t k, long long *out_max_sum)
{
    if (!arr || !out_max_sum)
    {
        return ARR_ERR_NULL;
    }
    if (k == 0 || k > size)
    {
        return ARR_ERR_BOUNDS;
    }
    long long window = 0;
    for (size_t i = 0; i < k; ++i)
    {
        window += arr[i];
    }
    long long best = window;
    for (size_t i = k; i < size; ++i)
    {
        window += arr[i] - arr[i - k];
        if (window > best)
        {
            best = window;
        }
    }
    *out_max_sum = best;
    return ARR_OK;
}

/* Копирует срез [start; end) в dst с контролем вместимости */
int arr_copy_range(
    const int *src,
    size_t src_size,
    size_t start,
    size_t end,
    int *dst,
    size_t dst_cap,
    size_t *out_copied)
{
    if (!src || !dst)
    {
        return ARR_ERR_NULL;
    }
    if (start > end || end > src_size)
    {
        return ARR_ERR_BOUNDS;
    }
    size_t count = end - start;
    if (count > dst_cap)
    {
        return ARR_ERR_FULL;
    }
    for (size_t i = 0; i < count; ++i)
    {
        dst[i] = src[start + i];
    }
    if (out_copied)
    {
        *out_copied = count;
    }
    return ARR_OK;
}

/* Копирует в dst элементы, удовлетворяющие pred (аналог copy_if) */
int arr_copy_if(
    const int *src,
    size_t src_size,
    int *dst,
    size_t dst_cap,
    arr_pred_fn pred,
    size_t *out_count)
{
    if (!src || !dst || !pred)
    {
        return ARR_ERR_NULL;
    }
    size_t count = 0;
    for (size_t i = 0; i < src_size; ++i)
    {
        if (pred(src[i]))
        {
            if (count >= dst_cap)
            {
                return ARR_ERR_FULL;
            }
            dst[count++] = src[i];
        }
    }
    if (out_count)
    {
        *out_count = count;
    }
    return ARR_OK;
}

/* Копирует в dst элементы, НЕ удовлетворяющие pred (аналог remove_copy_if) */
int arr_remove_copy_if(
    const int *src,
    size_t src_size,
    int *dst,
    size_t dst_cap,
    arr_pred_fn pred,
    size_t *out_count)
{
    if (!src || !dst || !pred)
    {
        return ARR_ERR_NULL;
    }
    size_t count = 0;
    for (size_t i = 0; i < src_size; ++i)
    {
        if (!pred(src[i]))
        {
            if (count >= dst_cap)
            {
                return ARR_ERR_FULL;
            }
            dst[count++] = src[i];
        }
    }
    if (out_count)
    {
        *out_count = count;
    }
    return ARR_OK;
}

/* Фильтрует чётные числа в dst */
int arr_filter_even(const int *src, size_t src_size, int *dst, size_t dst_cap, size_t *out_count)
{
    if (!src || !dst)
    {
        return ARR_ERR_NULL;
    }
    size_t count = 0;
    for (size_t i = 0; i < src_size; ++i)
    {
        if (src[i] % 2 == 0)
        {
            if (count >= dst_cap)
            {
                return ARR_ERR_FULL;
            }
            dst[count++] = src[i];
        }
    }
    if (out_count)
    {
        *out_count = count;
    }
    return ARR_OK;
}

/* Переупорядочивает на месте: сначала элементы с pred != 0, затем остальные */
int arr_partition_predicate(int *arr, size_t size, arr_pred_fn pred, size_t *true_count)
{
    if (!pred || (!arr && size > 0))
    {
        return ARR_ERR_NULL;
    }
    size_t left = 0;
    size_t right = size;
    while (left < right)
    {
        if (pred(arr[left]))
        {
            ++left;
        }
        else
        {
            --right;
            int tmp = arr[left];
            arr[left] = arr[right];
            arr[right] = tmp;
        }
    }
    if (true_count)
    {
        *true_count = left;
    }
    return ARR_OK;
}

/* Разбиение на месте: чётные в начало, нечётные в конец */
int arr_partition_even_first(int *arr, size_t size, size_t *even_count)
{
    if (!arr && size > 0)
    {
        return ARR_ERR_NULL;
    }
    size_t left = 0;
    size_t right = size;
    while (left < right)
    {
        if (arr[left] % 2 == 0)
        {
            ++left;
        }
        else
        {
            --right;
            int tmp = arr[left];
            arr[left] = arr[right];
            arr[right] = tmp;
        }
    }
    if (even_count)
    {
        *even_count = left;
    }
    return ARR_OK;
}

/* Сливает два отсортированных массива в dst за O(n + m) */
int arr_merge_sorted(
    const int *a,
    size_t size_a,
    const int *b,
    size_t size_b,
    int *dst,
    size_t dst_cap,
    size_t *out_size)
{
    if (!dst || (!a && size_a > 0) || (!b && size_b > 0))
    {
        return ARR_ERR_NULL;
    }
    if (size_a > dst_cap || size_b > dst_cap - size_a)
    {
        return ARR_ERR_FULL;
    }
    size_t i = 0;
    size_t j = 0;
    size_t k = 0;
    while (i < size_a && j < size_b)
    {
        dst[k++] = (a[i] <= b[j]) ? a[i++] : b[j++];
    }
    while (i < size_a)
    {
        dst[k++] = a[i++];
    }
    while (j < size_b)
    {
        dst[k++] = b[j++];
    }
    if (out_size)
    {
        *out_size = k;
    }
    return ARR_OK;
}

/* Пересечение двух отсортированных массивов без дубликатов в результате */
int arr_intersect_sorted(
    const int *a,
    size_t size_a,
    const int *b,
    size_t size_b,
    int *dst,
    size_t dst_cap,
    size_t *out_size)
{
    if (!dst || (!a && size_a > 0) || (!b && size_b > 0))
    {
        return ARR_ERR_NULL;
    }
    size_t i = 0;
    size_t j = 0;
    size_t k = 0;
    while (i < size_a && j < size_b)
    {
        if (a[i] < b[j])
        {
            ++i;
        }
        else if (a[i] > b[j])
        {
            ++j;
        }
        else
        {
            if (k == 0 || dst[k - 1] != a[i])
            {
                if (k >= dst_cap)
                {
                    return ARR_ERR_FULL;
                }
                dst[k++] = a[i];
            }
            ++i;
            ++j;
        }
    }
    if (out_size)
    {
        *out_size = k;
    }
    return ARR_OK;
}

/* Разность множеств (a \ b) для отсортированных массивов */
int arr_diff_sorted(
    const int *a,
    size_t size_a,
    const int *b,
    size_t size_b,
    int *dst,
    size_t dst_cap,
    size_t *out_size)
{
    if (!dst || (!a && size_a > 0) || (!b && size_b > 0))
    {
        return ARR_ERR_NULL;
    }
    size_t i = 0;
    size_t j = 0;
    size_t k = 0;
    while (i < size_a)
    {
        while (j < size_b && b[j] < a[i])
        {
            ++j;
        }
        if (j == size_b || b[j] > a[i])
        {
            if (k == 0 || dst[k - 1] != a[i])
            {
                if (k >= dst_cap)
                {
                    return ARR_ERR_FULL;
                }
                dst[k++] = a[i];
            }
        }
        ++i;
    }
    if (out_size)
    {
        *out_size = k;
    }
    return ARR_OK;
}

/* Симметрическая разность (элементы ровно в одном из отсортированных массивов) */
int arr_symmetric_diff_sorted(
    const int *a,
    size_t size_a,
    const int *b,
    size_t size_b,
    int *dst,
    size_t dst_cap,
    size_t *out_size)
{
    if (!dst || (!a && size_a > 0) || (!b && size_b > 0))
    {
        return ARR_ERR_NULL;
    }
    size_t i = 0;
    size_t j = 0;
    size_t k = 0;
    while (i < size_a && j < size_b)
    {
        if (a[i] < b[j])
        {
            if (k == 0 || dst[k - 1] != a[i])
            {
                if (k >= dst_cap)
                {
                    return ARR_ERR_FULL;
                }
                dst[k++] = a[i];
            }
            ++i;
        }
        else if (b[j] < a[i])
        {
            if (k == 0 || dst[k - 1] != b[j])
            {
                if (k >= dst_cap)
                {
                    return ARR_ERR_FULL;
                }
                dst[k++] = b[j];
            }
            ++j;
        }
        else
        {
            /* Пропускаем все копии общего элемента в обоих массивах */
            int common = a[i];
            while (i < size_a && a[i] == common)
            {
                ++i;
            }
            while (j < size_b && b[j] == common)
            {
                ++j;
            }
        }
    }
    while (i < size_a)
    {
        if (k == 0 || dst[k - 1] != a[i])
        {
            if (k >= dst_cap)
            {
                return ARR_ERR_FULL;
            }
            dst[k++] = a[i];
        }
        ++i;
    }
    while (j < size_b)
    {
        if (k == 0 || dst[k - 1] != b[j])
        {
            if (k >= dst_cap)
            {
                return ARR_ERR_FULL;
            }
            dst[k++] = b[j];
        }
        ++j;
    }
    if (out_size)
    {
        *out_size = k;
    }
    return ARR_OK;
}

/* Сортировки */

/* Быстрая сортировка по возрастанию через qsort: O(n log n) в среднем */
void arr_sort_asc(int *arr, size_t size)
{
    if (!arr || size < 2)
    {
        return;
    }
    qsort(arr, size, sizeof(int), arr_cmp_int_asc);
}

/* Быстрая сортировка по убыванию через qsort: O(n log n) в среднем */
void arr_sort_desc(int *arr, size_t size)
{
    if (!arr || size < 2)
    {
        return;
    }
    qsort(arr, size, sizeof(int), arr_cmp_int_desc);
}

/* Сортировка через qsort с пользовательским компаратором */
void arr_sort_custom(int *arr, size_t size, arr_cmp_fn cmp)
{
    if (!arr || !cmp || size < 2)
    {
        return;
    }
    qsort(arr, size, sizeof(int), cmp);
}

/* Пузырьковая сортировка с ранним выходом: O(n^2), лучше O(n), память O(1) */
void arr_sort_bubble(int *arr, size_t size)
{
    if (!arr || size < 2)
    {
        return;
    }
    for (size_t i = 0; i + 1 < size; ++i)
    {
        int swapped = 0;
        for (size_t j = 0; j + 1 < size - i; ++j)
        {
            if (arr[j] > arr[j + 1])
            {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped)
        {
            break;
        }
    }
}

/* Сортировка выбором: O(n^2), минимум обменов O(n), память O(1) */
void arr_sort_selection(int *arr, size_t size)
{
    if (!arr || size < 2)
    {
        return;
    }
    for (size_t i = 0; i + 1 < size; ++i)
    {
        size_t min_i = i;
        for (size_t j = i + 1; j < size; ++j)
        {
            if (arr[j] < arr[min_i])
            {
                min_i = j;
            }
        }
        if (min_i != i)
        {
            int tmp = arr[i];
            arr[i] = arr[min_i];
            arr[min_i] = tmp;
        }
    }
}

/* Сортировка вставками: O(n^2), на почти отсортированных O(n), устойчивая, O(1) */
void arr_sort_insertion(int *arr, size_t size)
{
    if (!arr || size < 2)
    {
        return;
    }
    for (size_t i = 1; i < size; ++i)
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