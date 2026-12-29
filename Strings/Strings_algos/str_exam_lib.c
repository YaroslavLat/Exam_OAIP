/*
 * Данная лабораторная работа была удалена с ноутбука, восстановлена и написана
 * с нуля с помощью Gemini. Да, здесь везде вайб-код, но зато можно быстро
 * сориентироваться. Оригинальный код ЛР был удален. ЛР была защищена на 8 из 10,
 * группа 651001.
 *
 * Реализация библиотеки из 30 функций для работы со строками (ОАиП).
 * Все буферы нуль-терминированы. Без struct, enum и динамической памяти.
 */
#include "str_exam_lib.h"

#include <ctype.h>
#include <limits.h>

static unsigned char to_lower_ascii(unsigned char ch)
{
    if (ch >= 'A' && ch <= 'Z')
    {
        return (unsigned char)(ch + ('a' - 'A'));
    }
    return ch;
}

static unsigned char to_upper_ascii(unsigned char ch)
{
    if (ch >= 'a' && ch <= 'z')
    {
        return (unsigned char)(ch - ('a' - 'A'));
    }
    return ch;
}

static int is_latin_vowel(unsigned char ch)
{
    unsigned char c = to_lower_ascii(ch);
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' || c == 'y';
}

/* 1. Деление слова на слоги (упрощенное правило для латиницы) */
int str_split_syllables(const char *word, char *out, size_t out_cap)
{
    if (!word || !out || out_cap == 0)
    {
        return STR_LIB_ERR;
    }
    size_t i = 0;
    size_t k = 0;
    while (word[i] != '\0')
    {
        if (k + 1 >= out_cap)
        {
            out[0] = '\0';
            return STR_LIB_OVERFLOW;
        }
        out[k++] = word[i];
        if (word[i + 1] != '\0' && word[i + 2] != '\0')
        {
            unsigned char c0 = (unsigned char)word[i];
            unsigned char c1 = (unsigned char)word[i + 1];
            unsigned char c2 = (unsigned char)word[i + 2];
            if (is_latin_vowel(c0) && !is_latin_vowel(c1) && is_latin_vowel(c2))
            {
                if (k + 1 >= out_cap)
                {
                    out[0] = '\0';
                    return STR_LIB_OVERFLOW;
                }
                out[k++] = '-';
            }
        }
        ++i;
    }
    out[k] = '\0';
    return STR_LIB_OK;
}

/* 2. Поиск слова/подстроки внутри другого слова */
int str_find_inside_word(const char *word, const char *part, size_t *pos)
{
    if (!word || !part || part[0] == '\0')
    {
        return 0;
    }
    size_t w_len = str_len_custom(word);
    size_t p_len = str_len_custom(part);
    if (p_len > w_len)
    {
        return 0;
    }
    for (size_t i = 0; i <= w_len - p_len; ++i)
    {
        size_t j = 0;
        while (j < p_len && word[i + j] == part[j])
        {
            ++j;
        }
        if (j == p_len)
        {
            if (pos)
            {
                *pos = i;
            }
            return 1;
        }
    }
    return 0;
}

/* 3. Создание палиндрома из строки (зеркальное дописывание в конец) */
int str_make_palindrome(const char *src, char *out, size_t out_cap)
{
    if (!src || !out || out_cap == 0)
    {
        return STR_LIB_ERR;
    }
    size_t len = str_len_custom(src);
    if (len == 0)
    {
        out[0] = '\0';
        return STR_LIB_OK;
    }
    size_t total = len + (len - 1);
    if (total + 1 > out_cap)
    {
        out[0] = '\0';
        return STR_LIB_OVERFLOW;
    }
    for (size_t i = 0; i < len; ++i)
    {
        out[i] = src[i];
    }
    size_t k = len;
    for (size_t i = len - 1; i > 0; --i)
    {
        out[k++] = src[i - 1];
    }
    out[k] = '\0';
    return STR_LIB_OK;
}

/* 4. Добавление новых символов в конец строки с проверкой буфера */
int str_append_chars(char *dst, size_t dst_cap, const char *suffix)
{
    if (!dst || !suffix || dst_cap == 0)
    {
        return STR_LIB_ERR;
    }
    size_t dst_len = str_len_custom(dst);
    if (dst_len >= dst_cap)
    {
        return STR_LIB_ERR;
    }
    size_t suf_len = str_len_custom(suffix);
    if (dst_len + suf_len + 1 > dst_cap)
    {
        return STR_LIB_OVERFLOW;
    }
    for (size_t i = 0; i < suf_len; ++i)
    {
        dst[dst_len + i] = suffix[i];
    }
    dst[dst_len + suf_len] = '\0';
    return STR_LIB_OK;
}

/* 5. Удаление всех вхождений символа target на месте */
int str_remove_char(char *str, char target, size_t *removed_count)
{
    if (!str)
    {
        return STR_LIB_ERR;
    }
    size_t write_idx = 0;
    size_t removed = 0;
    for (size_t read_idx = 0; str[read_idx] != '\0'; ++read_idx)
    {
        if (str[read_idx] == target)
        {
            ++removed;
        }
        else
        {
            str[write_idx++] = str[read_idx];
        }
    }
    str[write_idx] = '\0';
    if (removed_count)
    {
        *removed_count = removed;
    }
    return STR_LIB_OK;
}

/* 6. Сортировка массива строк вставками */
int str_sort_array(char arr[][STR_MAX_WORD_LEN + 1], size_t count)
{
    if (!arr && count > 0)
    {
        return STR_LIB_ERR;
    }
    for (size_t i = 1; i < count; ++i)
    {
        char key[STR_MAX_WORD_LEN + 1];
        str_copy_safe(key, sizeof(key), arr[i]);
        size_t j = i;
        while (j > 0)
        {
            size_t k = 0;
            while (arr[j - 1][k] != '\0' && key[k] != '\0' && arr[j - 1][k] == key[k])
            {
                ++k;
            }
            if ((unsigned char)arr[j - 1][k] <= (unsigned char)key[k])
            {
                break;
            }
            str_copy_safe(arr[j], sizeof(arr[j]), arr[j - 1]);
            --j;
        }
        str_copy_safe(arr[j], sizeof(arr[j]), key);
    }
    return STR_LIB_OK;
}

/* 7. Собственный подсчет длины строки */
size_t str_len_custom(const char *s)
{
    if (!s)
    {
        return 0;
    }
    size_t len = 0;
    while (s[len] != '\0')
    {
        ++len;
    }
    return len;
}

/* 8. Безопасное копирование строки */
int str_copy_safe(char *dst, size_t dst_cap, const char *src)
{
    if (!dst || !src || dst_cap == 0)
    {
        return STR_LIB_ERR;
    }
    size_t i = 0;
    while (src[i] != '\0')
    {
        if (i + 1 >= dst_cap)
        {
            dst[0] = '\0';
            return STR_LIB_OVERFLOW;
        }
        dst[i] = src[i];
        ++i;
    }
    dst[i] = '\0';
    return STR_LIB_OK;
}

/* 9. Безопасная конкатенация строк */
int str_concat_safe(char *dst, size_t dst_cap, const char *src)
{
    return str_append_chars(dst, dst_cap, src);
}

/* 10. Сравнение двух строк без учета регистра (0 - равны) */
int str_cmp_ignore_case(const char *a, const char *b)
{
    if (!a || !b)
    {
        return (a == b) ? 0 : -1;
    }
    size_t i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        unsigned char ca = to_lower_ascii((unsigned char)a[i]);
        unsigned char cb = to_lower_ascii((unsigned char)b[i]);
        if (ca != cb)
        {
            return (ca < cb) ? -1 : 1;
        }
        ++i;
    }
    if (a[i] == b[i])
    {
        return 0;
    }
    return (a[i] == '\0') ? -1 : 1;
}

/* 11. Разворот строки на месте */
int str_reverse_inplace(char *str)
{
    if (!str)
    {
        return STR_LIB_ERR;
    }
    size_t len = str_len_custom(str);
    if (len < 2)
    {
        return STR_LIB_OK;
    }
    size_t left = 0;
    size_t right = len - 1;
    while (left < right)
    {
        char tmp = str[left];
        str[left] = str[right];
        str[right] = tmp;
        ++left;
        --right;
    }
    return STR_LIB_OK;
}

/* 12. Подсчет количества слов (разделители - пробельные символы) */
size_t str_count_words(const char *str)
{
    if (!str)
    {
        return 0;
    }
    size_t count = 0;
    int in_word = 0;
    for (size_t i = 0; str[i] != '\0'; ++i)
    {
        if (isspace((unsigned char)str[i]))
        {
            in_word = 0;
        }
        else if (!in_word)
        {
            in_word = 1;
            ++count;
        }
    }
    return count;
}

/* 13. Удаление пробелов в начале и конце строки (trim) */
int str_trim_spaces(char *str)
{
    if (!str)
    {
        return STR_LIB_ERR;
    }
    size_t start = 0;
    while (str[start] != '\0' && isspace((unsigned char)str[start]))
    {
        ++start;
    }
    size_t end = str_len_custom(str);
    while (end > start && isspace((unsigned char)str[end - 1]))
    {
        --end;
    }
    size_t k = 0;
    for (size_t i = start; i < end; ++i)
    {
        str[k++] = str[i];
    }
    str[k] = '\0';
    return STR_LIB_OK;
}

/* 14. Сжатие повторяющихся пробелов до одного */
int str_collapse_spaces(const char *src, char *out, size_t out_cap)
{
    if (!src || !out || out_cap == 0)
    {
        return STR_LIB_ERR;
    }
    size_t k = 0;
    int prev_space = 0;
    for (size_t i = 0; src[i] != '\0'; ++i)
    {
        if (isspace((unsigned char)src[i]))
        {
            if (!prev_space)
            {
                if (k + 1 >= out_cap)
                {
                    out[0] = '\0';
                    return STR_LIB_OVERFLOW;
                }
                out[k++] = ' ';
                prev_space = 1;
            }
        }
        else
        {
            if (k + 1 >= out_cap)
            {
                out[0] = '\0';
                return STR_LIB_OVERFLOW;
            }
            out[k++] = src[i];
            prev_space = 0;
        }
    }
    out[k] = '\0';
    return STR_LIB_OK;
}

/* 15. Проверка, является ли строка палиндромом (без учета регистра и пробелов) */
int str_is_palindrome_ci(const char *str)
{
    if (!str)
    {
        return 0;
    }
    size_t len = str_len_custom(str);
    if (len == 0)
    {
        return 1;
    }
    size_t left = 0;
    size_t right = len - 1;
    while (left < right)
    {
        while (left < right && isspace((unsigned char)str[left]))
        {
            ++left;
        }
        while (left < right && isspace((unsigned char)str[right]))
        {
            --right;
        }
        if (to_lower_ascii((unsigned char)str[left]) !=
            to_lower_ascii((unsigned char)str[right]))
        {
            return 0;
        }
        ++left;
        if (right == 0)
        {
            break;
        }
        --right;
    }
    return 1;
}

/* 16. Поиск первого вхождения подстроки (индекс или -1) */
int str_find_substring(const char *text, const char *pattern)
{
    size_t pos = 0;
    if (!text || !pattern)
    {
        return -1;
    }
    if (pattern[0] == '\0')
    {
        return 0;
    }
    if (str_find_inside_word(text, pattern, &pos))
    {
        return (int)pos;
    }
    return -1;
}

/* 17. Лаба 7 (вариант 16). Разбор служебных слов через запятую */
int lab_parse_stop_words(
    const char *raw_list,
    char stop_words[STR_MAX_TOKENS][STR_MAX_TOKEN_LEN + 1],
    size_t *stop_count)
{
    if (!raw_list || !stop_words || !stop_count)
    {
        return STR_LIB_ERR;
    }
    *stop_count = 0;
    size_t i = 0;
    while (raw_list[i] != '\0')
    {
        while (raw_list[i] != '\0' &&
               (raw_list[i] == ',' || isspace((unsigned char)raw_list[i])))
        {
            ++i;
        }
        if (raw_list[i] == '\0')
        {
            break;
        }
        if (*stop_count >= STR_MAX_TOKENS)
        {
            return STR_LIB_OVERFLOW;
        }
        size_t len = 0;
        while (raw_list[i] != '\0' && raw_list[i] != ',')
        {
            unsigned char ch = (unsigned char)raw_list[i];
            if (!isspace(ch))
            {
                if (len >= STR_MAX_TOKEN_LEN)
                {
                    return STR_LIB_OVERFLOW;
                }
                stop_words[*stop_count][len++] = (char)to_lower_ascii(ch);
            }
            ++i;
        }
        if (len > 0)
        {
            stop_words[*stop_count][len] = '\0';
            ++(*stop_count);
        }
    }
    return STR_LIB_OK;
}

/* 18. Лаба 7 (вариант 16). Построение аббревиатуры */
int lab_build_abbreviation(
    const char *text,
    const char stop_words[STR_MAX_TOKENS][STR_MAX_TOKEN_LEN + 1],
    size_t stop_count,
    char *abbr_out,
    size_t abbr_cap)
{
    if (!text || !stop_words || !abbr_out || abbr_cap == 0)
    {
        return STR_LIB_ERR;
    }
    size_t i = 0;
    size_t out_len = 0;
    char token[STR_MAX_TOKEN_LEN + 1];

    while (text[i] != '\0')
    {
        while (text[i] != '\0' && !isalnum((unsigned char)text[i]))
        {
            ++i;
        }
        if (text[i] == '\0')
        {
            break;
        }
        size_t t_len = 0;
        while (text[i] != '\0' && isalnum((unsigned char)text[i]))
        {
            if (t_len < STR_MAX_TOKEN_LEN)
            {
                token[t_len++] = text[i];
            }
            ++i;
        }
        token[t_len] = '\0';

        int is_stop = 0;
        for (size_t s = 0; s < stop_count; ++s)
        {
            if (str_cmp_ignore_case(token, stop_words[s]) == 0)
            {
                is_stop = 1;
                break;
            }
        }
        if (is_stop)
        {
            continue;
        }
        if (out_len + 1 >= abbr_cap)
        {
            abbr_out[0] = '\0';
            return STR_LIB_OVERFLOW;
        }
        unsigned char first = (unsigned char)token[0];
        abbr_out[out_len++] = isdigit(first)
            ? (char)first
            : (char)to_upper_ascii(first);
    }
    abbr_out[out_len] = '\0';
    return STR_LIB_OK;
}

/* 19. Подсчет числа вхождений подстроки */
size_t str_count_substr(const char *text, const char *pattern, int allow_overlap)
{
    if (!text || !pattern || pattern[0] == '\0')
    {
        return 0;
    }
    size_t t_len = str_len_custom(text);
    size_t p_len = str_len_custom(pattern);
    if (p_len > t_len)
    {
        return 0;
    }
    size_t count = 0;
    size_t i = 0;
    while (i <= t_len - p_len)
    {
        size_t j = 0;
        while (j < p_len && text[i + j] == pattern[j])
        {
            ++j;
        }
        if (j == p_len)
        {
            ++count;
            i += allow_overlap ? 1 : p_len;
        }
        else
        {
            ++i;
        }
    }
    return count;
}

/* 20. Замена первого вхождения old_sub на new_sub */
int str_replace_first(
    const char *src,
    const char *old_sub,
    const char *new_sub,
    char *out,
    size_t out_cap)
{
    if (!src || !old_sub || !new_sub || !out || out_cap == 0)
    {
        return STR_LIB_ERR;
    }
    int pos = str_find_substring(src, old_sub);
    if (pos < 0)
    {
        return str_copy_safe(out, out_cap, src);
    }
    size_t p = (size_t)pos;
    size_t old_len = str_len_custom(old_sub);
    size_t new_len = str_len_custom(new_sub);
    size_t src_len = str_len_custom(src);
    size_t total_len = src_len - old_len + new_len;
    if (total_len + 1 > out_cap)
    {
        out[0] = '\0';
        return STR_LIB_OVERFLOW;
    }
    size_t k = 0;
    for (size_t i = 0; i < p; ++i)
    {
        out[k++] = src[i];
    }
    for (size_t i = 0; i < new_len; ++i)
    {
        out[k++] = new_sub[i];
    }
    for (size_t i = p + old_len; i < src_len; ++i)
    {
        out[k++] = src[i];
    }
    out[k] = '\0';
    return STR_LIB_OK;
}

/* 21. Замена всех неперекрывающихся вхождений old_sub на new_sub */
int str_replace_all(
    const char *src,
    const char *old_sub,
    const char *new_sub,
    char *out,
    size_t out_cap)
{
    if (!src || !old_sub || !new_sub || !out || out_cap == 0 || old_sub[0] == '\0')
    {
        return STR_LIB_ERR;
    }
    size_t old_len = str_len_custom(old_sub);
    size_t new_len = str_len_custom(new_sub);
    size_t i = 0;
    size_t k = 0;
    while (src[i] != '\0')
    {
        size_t j = 0;
        while (old_sub[j] != '\0' && src[i + j] == old_sub[j])
        {
            ++j;
        }
        if (old_sub[j] == '\0')
        {
            if (k + new_len + 1 > out_cap)
            {
                out[0] = '\0';
                return STR_LIB_OVERFLOW;
            }
            for (size_t m = 0; m < new_len; ++m)
            {
                out[k++] = new_sub[m];
            }
            i += old_len;
        }
        else
        {
            if (k + 2 > out_cap)
            {
                out[0] = '\0';
                return STR_LIB_OVERFLOW;
            }
            out[k++] = src[i++];
        }
    }
    out[k] = '\0';
    return STR_LIB_OK;
}

/* 22. Проверка префикса строки */
int str_starts_with(const char *str, const char *prefix)
{
    if (!str || !prefix)
    {
        return 0;
    }
    size_t i = 0;
    while (prefix[i] != '\0')
    {
        if (str[i] != prefix[i])
        {
            return 0;
        }
        ++i;
    }
    return 1;
}

/* 23. Проверка суффикса строки */
int str_ends_with(const char *str, const char *suffix)
{
    if (!str || !suffix)
    {
        return 0;
    }
    size_t s_len = str_len_custom(str);
    size_t p_len = str_len_custom(suffix);
    if (p_len > s_len)
    {
        return 0;
    }
    size_t offset = s_len - p_len;
    for (size_t i = 0; i < p_len; ++i)
    {
        if (str[offset + i] != suffix[i])
        {
            return 0;
        }
    }
    return 1;
}

/* 24. Перевод ASCII-букв строки в верхний регистр на месте */
int str_to_upper_inplace(char *str)
{
    if (!str)
    {
        return STR_LIB_ERR;
    }
    for (size_t i = 0; str[i] != '\0'; ++i)
    {
        str[i] = (char)to_upper_ascii((unsigned char)str[i]);
    }
    return STR_LIB_OK;
}

/* 25. Перевод ASCII-букв строки в нижний регистр на месте */
int str_to_lower_inplace(char *str)
{
    if (!str)
    {
        return STR_LIB_ERR;
    }
    for (size_t i = 0; str[i] != '\0'; ++i)
    {
        str[i] = (char)to_lower_ascii((unsigned char)str[i]);
    }
    return STR_LIB_OK;
}

/* 26. Удаление соседних дубликатов символов */
int str_dedup_adjacent(const char *src, char *out, size_t out_cap)
{
    if (!src || !out || out_cap == 0)
    {
        return STR_LIB_ERR;
    }
    if (src[0] == '\0')
    {
        out[0] = '\0';
        return STR_LIB_OK;
    }
    size_t k = 0;
    out[k++] = src[0];
    for (size_t i = 1; src[i] != '\0'; ++i)
    {
        if (src[i] != src[i - 1])
        {
            if (k + 2 > out_cap)
            {
                out[0] = '\0';
                return STR_LIB_OVERFLOW;
            }
            out[k++] = src[i];
        }
    }
    out[k] = '\0';
    return STR_LIB_OK;
}

/* 27. Подсчет латинских гласных и согласных */
int str_count_vowels_consonants(const char *str, size_t *vowels, size_t *consonants)
{
    if (!str || !vowels || !consonants)
    {
        return STR_LIB_ERR;
    }
    *vowels = 0;
    *consonants = 0;
    for (size_t i = 0; str[i] != '\0'; ++i)
    {
        unsigned char c = to_lower_ascii((unsigned char)str[i]);
        if (c >= 'a' && c <= 'z')
        {
            if (is_latin_vowel(c))
            {
                ++(*vowels);
            }
            else
            {
                ++(*consonants);
            }
        }
    }
    return STR_LIB_OK;
}

/* 28. Извлечение N-го слова (разделитель - пробельные символы) */
int str_get_word_at(const char *str, size_t index, char *out, size_t out_cap)
{
    if (!str || !out || out_cap == 0)
    {
        return STR_LIB_ERR;
    }
    size_t i = 0;
    size_t current = 0;
    while (str[i] != '\0')
    {
        while (str[i] != '\0' && isspace((unsigned char)str[i]))
        {
            ++i;
        }
        if (str[i] == '\0')
        {
            break;
        }
        size_t start = i;
        while (str[i] != '\0' && !isspace((unsigned char)str[i]))
        {
            ++i;
        }
        if (current == index)
        {
            size_t len = i - start;
            if (len + 1 > out_cap)
            {
                out[0] = '\0';
                return STR_LIB_OVERFLOW;
            }
            for (size_t k = 0; k < len; ++k)
            {
                out[k] = str[start + k];
            }
            out[len] = '\0';
            return STR_LIB_OK;
        }
        ++current;
    }
    out[0] = '\0';
    return STR_LIB_ERR;
}

/* 29. Безопасный разбор знакового целого числа с проверкой переполнения */
int str_parse_int_safe(const char *str, int *out_value)
{
    if (!str || !out_value)
    {
        return STR_LIB_ERR;
    }
    size_t i = 0;
    while (str[i] != '\0' && isspace((unsigned char)str[i]))
    {
        ++i;
    }
    int sign = 1;
    if (str[i] == '+' || str[i] == '-')
    {
        sign = (str[i] == '-') ? -1 : 1;
        ++i;
    }
    if (str[i] < '0' || str[i] > '9')
    {
        return STR_LIB_ERR;
    }
    long long acc = 0;
    while (str[i] >= '0' && str[i] <= '9')
    {
        int digit = str[i] - '0';
        acc = acc * 10 + digit;
        if (sign == 1 && acc > INT_MAX)
        {
            return STR_LIB_OVERFLOW;
        }
        if (sign == -1 && -acc < INT_MIN)
        {
            return STR_LIB_OVERFLOW;
        }
        ++i;
    }
    while (str[i] != '\0' && isspace((unsigned char)str[i]))
    {
        ++i;
    }
    if (str[i] != '\0')
    {
        return STR_LIB_ERR;
    }
    *out_value = (int)(acc * sign);
    return STR_LIB_OK;
}

/* 30. Удаление всех пробельных символов из строки на месте */
int str_remove_all_spaces(char *str)
{
    if (!str)
    {
        return STR_LIB_ERR;
    }
    size_t write_idx = 0;
    for (size_t i = 0; str[i] != '\0'; ++i)
    {
        if (!isspace((unsigned char)str[i]))
        {
            str[write_idx++] = str[i];
        }
    }
    str[write_idx] = '\0';
    return STR_LIB_OK;
}