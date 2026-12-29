/*
 * Данная лабораторная работа была удалена с ноутбука, восстановлена и написана
 * с нуля с помощью Gemini. Да, здесь везде вайб-код, но зато можно быстро
 * сориентироваться. Оригинальный код ЛР был удален. ЛР была защищена на 8 из 10,
 * группа 651001.
 *
 * Заголовочный файл модуля обработки строк (Вариант 16: Аббревиатура из слов).
 * Без struct, enum и динамической памяти.
 */
#ifndef TEXT_PROCESSING_H
#define TEXT_PROCESSING_H

#include <stddef.h>

 /* Максимальные размеры по условию лабораторной работы (без учета '\0') */
#define MAX_TEXT_LEN 1023
#define MAX_STOPWORDS_STR_LEN 1023
#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 31
#define MAX_ABBR_LEN 100

/* Коды возврата функций (вместо enum) */
#define TP_OK 0
#define TP_ERR_NULL 1
#define TP_ERR_OVERFLOW 2

/* Безопасный построчный ввод в фиксированный буфер */
int tp_read_line(char* buf, size_t capacity, int* was_truncated);

/* Подсчет категорий символов через отдельные счетчики */
int tp_count_char_stats(
    const char* text,
    size_t* letters,
    size_t* digits,
    size_t* spaces,
    size_t* punctuation,
    size_t* other);

/* Разбор строки служебных слов, разделенных запятыми */
int tp_parse_stop_words(
    const char* raw_list,
    char stop_words[MAX_TOKENS][MAX_TOKEN_LEN + 1],
    size_t* stop_count);

/* Основной алгоритм Варианта 16: построение аббревиатуры */
int tp_build_abbreviation(
    const char* text,
    const char stop_words[MAX_TOKENS][MAX_TOKEN_LEN + 1],
    size_t stop_count,
    char* abbr_out,
    size_t abbr_capacity,
    size_t* tokens_total,
    size_t* tokens_skipped);

/* Альтернативный независимый алгоритм для перекрестной проверки */
int tp_build_abbreviation_alt(
    const char* text,
    const char* raw_stop_words,
    char* abbr_out,
    size_t abbr_capacity);

/* Сравнение двух строк без учета регистра (ASCII) */
int tp_equals_ignore_case(const char* a, const char* b);

#endif