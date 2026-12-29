/*
 * Данная лабораторная работа была удалена с ноутбука, восстановлена и написана
 * с нуля с помощью Gemini. Да, здесь везде вайб-код, но зато можно быстро
 * сориентироваться. Оригинальный код ЛР был удален. ЛР была защищена на 8 из 10,
 * группа 651001.
 *
 * Заголовочный файл библиотеки из 30 функций для работы со строками (ОАиП).
 * Без struct, enum и динамической памяти.
 */
#ifndef STR_EXAM_LIB_H
#define STR_EXAM_LIB_H

#include <stddef.h>

#define STR_LIB_OK 0
#define STR_LIB_ERR 1
#define STR_LIB_OVERFLOW 2

#define STR_MAX_WORD_LEN 127
#define STR_MAX_TOKENS 100
#define STR_MAX_TOKEN_LEN 31

/* 1. Деление слова на слоги (разделитель '-' между слогами) */
int str_split_syllables(const char *word, char *out, size_t out_cap);

/* 2. Поиск слова/подстроки внутри другого слова (1 - найдено, 0 - нет) */
int str_find_inside_word(const char *word, const char *part, size_t *pos);

/* 3. Создание палиндрома из строки (зеркальное дописывание в конец) */
int str_make_palindrome(const char *src, char *out, size_t out_cap);

/* 4. Добавление новых символов в конец строки с проверкой буфера */
int str_append_chars(char *dst, size_t dst_cap, const char *suffix);

/* 5. Удаление всех вхождений заданного символа из строки на месте */
int str_remove_char(char *str, char target, size_t *removed_count);

/* 6. Сортировка массива строк (вставка / лексикографический порядок) */
int str_sort_array(char arr[][STR_MAX_WORD_LEN + 1], size_t count);

/* 7. Собственный подсчет длины строки */
size_t str_len_custom(const char *s);

/* 8. Безопасное копирование строки */
int str_copy_safe(char *dst, size_t dst_cap, const char *src);

/* 9. Безопасная конкатенация строк */
int str_concat_safe(char *dst, size_t dst_cap, const char *src);

/* 10. Сравнение двух строк без учета регистра (ASCII) */
int str_cmp_ignore_case(const char *a, const char *b);

/* 11. Разворот строки на месте */
int str_reverse_inplace(char *str);

/* 12. Подсчет количества слов (разделители - пробельные символы) */
size_t str_count_words(const char *str);

/* 13. Удаление пробелов в начале и конце строки (trim) */
int str_trim_spaces(char *str);

/* 14. Сжатие повторяющихся пробелов до одного */
int str_collapse_spaces(const char *src, char *out, size_t out_cap);

/* 15. Проверка, является ли строка палиндромом (без учета регистра) */
int str_is_palindrome_ci(const char *str);

/* 16. Поиск первого вхождения подстроки (возврат индекса или -1) */
int str_find_substring(const char *text, const char *pattern);

/* 17. Лаба 7 (вариант 16). Разбор служебных слов через запятую */
int lab_parse_stop_words(
    const char *raw_list,
    char stop_words[STR_MAX_TOKENS][STR_MAX_TOKEN_LEN + 1],
    size_t *stop_count);

/* 18. Лаба 7 (вариант 16). Построение аббревиатуры с учетом служебных слов */
int lab_build_abbreviation(
    const char *text,
    const char stop_words[STR_MAX_TOKENS][STR_MAX_TOKEN_LEN + 1],
    size_t stop_count,
    char *abbr_out,
    size_t abbr_cap);

/* 19. Подсчет вхождений подстроки (allow_overlap: 1 - с перекрытиями, 0 - без) */
size_t str_count_substr(const char *text, const char *pattern, int allow_overlap);

/* 20. Замена первого вхождения подстроки с контролем буфера */
int str_replace_first(
    const char *src,
    const char *old_sub,
    const char *new_sub,
    char *out,
    size_t out_cap);

/* 21. Замена всех вхождений подстроки (без перекрытий) с контролем буфера */
int str_replace_all(
    const char *src,
    const char *old_sub,
    const char *new_sub,
    char *out,
    size_t out_cap);

/* 22. Проверка, начинается ли строка с заданного префикса */
int str_starts_with(const char *str, const char *prefix);

/* 23. Проверка, заканчивается ли строка заданным суффиксом */
int str_ends_with(const char *str, const char *suffix);

/* 24. Перевод всей строки в верхний регистр (ASCII) на месте */
int str_to_upper_inplace(char *str);

/* 25. Перевод всей строки в нижний регистр (ASCII) на месте */
int str_to_lower_inplace(char *str);

/* 26. Сжатие повторяющихся подряд символов (aaab -> ab) */
int str_dedup_adjacent(const char *src, char *out, size_t out_cap);

/* 27. Подсчет латинских гласных и согласных */
int str_count_vowels_consonants(const char *str, size_t *vowels, size_t *consonants);

/* 28. Извлечение N-го слова (0-индексация по пробелам) */
int str_get_word_at(const char *str, size_t index, char *out, size_t out_cap);

/* 29. Безопасный парсинг целого числа с проверкой переполнения int */
int str_parse_int_safe(const char *str, int *out_value);

/* 30. Удаление всех пробельных символов из строки на месте */
int str_remove_all_spaces(char *str);

#endif