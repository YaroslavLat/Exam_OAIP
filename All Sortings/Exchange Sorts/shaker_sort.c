/*
 * Шейкерная сортировка / сортировка перемешиванием (Shaker / Cocktail Sort).
 * Принцип: двусторонний пузырек. Сначала проходим слева направо, отправляя
 * максимум в конец, затем справа налево, отправляя минимум в начало.
 * Сложность: O(n^2) в среднем и худшем случае, O(n) на почти отсортированных
 * данных, память O(1).
 * Когда применять: когда в массиве есть "черепахи" (малые элементы в самом конце),
 * которые обычный пузырек сдвигает слишком медленно.
 */
#include <stddef.h>

void shaker_sort(int *arr, size_t n)
{
    if (!arr || n < 2)
    {
        return;
    }
    size_t left = 0;
    size_t right = n - 1;
    while (left < right)
    {
        int swapped = 0;
        /* Проход слева направо: максимум "всплывает" к правой границе */
        for (size_t i = left; i < right; ++i)
        {
            if (arr[i] > arr[i + 1])
            {
                int tmp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = tmp;
                swapped = 1;
            }
        }
        --right;
        if (!swapped)
        {
            break;
        }
        swapped = 0;
        /* Проход справа налево: минимум "опускается" к левой границе */
        for (size_t i = right; i > left; --i)
        {
            if (arr[i - 1] > arr[i])
            {
                int tmp = arr[i - 1];
                arr[i - 1] = arr[i];
                arr[i] = tmp;
                swapped = 1;
            }
        }
        ++left;
        if (!swapped)
        {
            break;
        }
    }
}