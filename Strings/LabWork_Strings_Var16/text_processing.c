/*
 * Данная лабораторная работа была удалена с ноутбука, восстановлена и написана
 * с нуля с помощью Gemini. Да, здесь везде вайб-код, но зато можно быстро
 * сориентироваться. Оригинальный код ЛР был удален. ЛР была защищена на 8 из 10,
 * группа 651001.
 *
 * Реализация модуля обработки строк для Варианта 16 ("Аббревиатура из слов").
 * Без struct, enum и динамической памяти.
 */
#include "text_processing.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

static int is_ascii_letter(unsigned char ch)
{
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static int is_ascii_digit(unsigned char ch)
{
    return ch >= '0' && ch <= '9';
}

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

static int is_token_char(unsigned char ch)
{
    return is_ascii_letter(ch) || is_ascii_digit(ch);
}

static void clear_stdin_line(void)
{
    int ch = getchar();
    while (ch != '\n' && ch != EOF)
    {
        ch = getchar();
    }
}

int tp_read_line(char* buf, size_t capacity, int* was_truncated)
{
    if (!buf || capacity == 0)
    {
        return TP_ERR_NULL;
    }
    if (was_truncated)
    {
        *was_truncated = 0;
    }
    if (!fgets(buf, (int)capacity, stdin))
    {
        buf[0] = '\0';
        return TP_OK;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n')
    {
        buf[len - 1] = '\0';
    }
    else if (len == capacity - 1)
    {
        /* Срезаем остаток длинной строки из потока ввода */
        clear_stdin_line();
        if (was_truncated)
        {
            *was_truncated = 1;
        }
    }
    return TP_OK;
}

int tp_count_char_stats(
    const char* text,
    size_t* letters,
    size_t* digits,
    size_t* spaces,
    size_t* punctuation,
    size_t* other)
{
    if (!text || !letters || !digits || !spaces || !punctuation || !other)
    {
        return TP_ERR_NULL;
    }
    *letters = 0;
    *digits = 0;
    *spaces = 0;
    *punctuation = 0;
    *other = 0;

    for (size_t i = 0; text[i] != '\0'; ++i)
    {
        /* Приведение к unsigned char обязательно для безопасного вызова ctype.h */
        unsigned char ch = (unsigned char)text[i];
        if (isalpha(ch))
        {
            ++(*letters);
        }
        else if (isdigit(ch))
        {
            ++(*digits);
        }
        else if (isspace(ch))
        {
            ++(*spaces);
        }
        else if (ispunct(ch))
        {
            ++(*punctuation);
        }
        else
        {
            ++(*other);
        }
    }
    return TP_OK;
}

int tp_equals_ignore_case(const char* a, const char* b)
{
    if (!a || !b)
    {
        return 0;
    }
    size_t i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        unsigned char ca = to_lower_ascii((unsigned char)a[i]);
        unsigned char cb = to_lower_ascii((unsigned char)b[i]);
        if (ca != cb)
        {
            return 0;
        }
        ++i;
    }
    return a[i] == '\0' && b[i] == '\0';
}

static int is_stop_word(
    const char* token,
    const char stop_words[MAX_TOKENS][MAX_TOKEN_LEN + 1],
    size_t stop_count)
{
    for (size_t i = 0; i < stop_count; ++i)
    {
        if (tp_equals_ignore_case(token, stop_words[i]))
        {
            return 1;
        }
    }
    return 0;
}

int tp_parse_stop_words(
    const char* raw_list,
    char stop_words[MAX_TOKENS][MAX_TOKEN_LEN + 1],
    size_t* stop_count)
{
    if (!raw_list || !stop_words || !stop_count)
    {
        return TP_ERR_NULL;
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
        if (*stop_count >= MAX_TOKENS)
        {
            return TP_ERR_OVERFLOW;
        }

        size_t len = 0;
        while (raw_list[i] != '\0' && raw_list[i] != ',')
        {
            unsigned char ch = (unsigned char)raw_list[i];
            if (!isspace(ch))
            {
                if (len >= MAX_TOKEN_LEN)
                {
                    return TP_ERR_OVERFLOW;
                }
                stop_words[*stop_count][len] = (char)to_lower_ascii(ch);
                ++len;
            }
            ++i;
        }

        if (len > 0)
        {
            stop_words[*stop_count][len] = '\0';
            ++(*stop_count);
        }
    }
    return TP_OK;
}

int tp_build_abbreviation(
    const char* text,
    const char stop_words[MAX_TOKENS][MAX_TOKEN_LEN + 1],
    size_t stop_count,
    char* abbr_out,
    size_t abbr_capacity,
    size_t* tokens_total,
    size_t* tokens_skipped)
{
    if (!text || !stop_words || !abbr_out || abbr_capacity == 0)
    {
        return TP_ERR_NULL;
    }
    if (tokens_total)
    {
        *tokens_total = 0;
    }
    if (tokens_skipped)
    {
        *tokens_skipped = 0;
    }

    size_t out_len = 0;
    size_t i = 0;
    char token[MAX_TOKEN_LEN + 1];

    while (text[i] != '\0')
    {
        while (text[i] != '\0' && !is_token_char((unsigned char)text[i]))
        {
            ++i;
        }
        if (text[i] == '\0')
        {
            break;
        }

        size_t tok_len = 0;
        while (text[i] != '\0' && is_token_char((unsigned char)text[i]))
        {
            if (tok_len < MAX_TOKEN_LEN)
            {
                token[tok_len] = text[i];
                ++tok_len;
            }
            ++i;
        }
        token[tok_len] = '\0';

        if (tokens_total)
        {
            ++(*tokens_total);
        }

        if (is_stop_word(token, stop_words, stop_count))
        {
            if (tokens_skipped)
            {
                ++(*tokens_skipped);
            }
            continue;
        }

        if (out_len + 1 >= abbr_capacity)
        {
            abbr_out[0] = '\0';
            return TP_ERR_OVERFLOW;
        }

        unsigned char first = (unsigned char)token[0];
        if (is_ascii_digit(first))
        {
            abbr_out[out_len] = (char)first;
        }
        else
        {
            abbr_out[out_len] = (char)to_upper_ascii(first);
        }
        ++out_len;
    }

    abbr_out[out_len] = '\0';
    return TP_OK;
}

int tp_build_abbreviation_alt(
    const char* text,
    const char* raw_stop_words,
    char* abbr_out,
    size_t abbr_capacity)
{
    if (!text || !raw_stop_words || !abbr_out || abbr_capacity == 0)
    {
        return TP_ERR_NULL;
    }

    char normalized[MAX_TEXT_LEN + 1];
    size_t n_len = 0;
    for (size_t i = 0; text[i] != '\0' && n_len < MAX_TEXT_LEN; ++i)
    {
        unsigned char ch = (unsigned char)text[i];
        if (is_token_char(ch))
        {
            normalized[n_len] = (char)ch;
        }
        else
        {
            normalized[n_len] = ' ';
        }
        ++n_len;
    }
    normalized[n_len] = '\0';

    char stops[MAX_TOKENS][MAX_TOKEN_LEN + 1];
    size_t stop_count = 0;
    int st = tp_parse_stop_words(raw_stop_words, stops, &stop_count);
    if (st != TP_OK)
    {
        return st;
    }

    size_t out_len = 0;
    size_t i = 0;
    while (normalized[i] != '\0')
    {
        while (normalized[i] == ' ')
        {
            ++i;
        }
        if (normalized[i] == '\0')
        {
            break;
        }
        char word[MAX_TOKEN_LEN + 1];
        size_t w_len = 0;
        while (normalized[i] != '\0' && normalized[i] != ' ')
        {
            if (w_len < MAX_TOKEN_LEN)
            {
                word[w_len] = normalized[i];
                ++w_len;
            }
            ++i;
        }
        word[w_len] = '\0';

        if (!is_stop_word(word, stops, stop_count))
        {
            if (out_len + 1 >= abbr_capacity)
            {
                abbr_out[0] = '\0';
                return TP_ERR_OVERFLOW;
            }
            unsigned char first = (unsigned char)word[0];
            abbr_out[out_len] = is_ascii_digit(first)
                ? (char)first
                : (char)to_upper_ascii(first);
            ++out_len;
        }
    }

    abbr_out[out_len] = '\0';
    return TP_OK;
}