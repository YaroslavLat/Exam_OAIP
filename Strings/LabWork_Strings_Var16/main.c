/*
 * Данная лабораторная работа была удалена с ноутбука, восстановлена и написана
 * с нуля с помощью Gemini. Да, здесь везде вайб-код, но зато можно быстро
 * сориентироваться. Оригинальный код ЛР был удален. ЛР была защищена на 8 из 10,
 * группа 651001.
 *
 * Основная программа для Варианта 16 ("Аббревиатура из слов").
 * Без struct, enum и динамической памяти.
 */
#include "text_processing.h"

#include <stdio.h>
#include <string.h>

int main(void)
{
    char text[MAX_TEXT_LEN + 1];
    char raw_stops[MAX_STOPWORDS_STR_LEN + 1];
    char stop_words[MAX_TOKENS][MAX_TOKEN_LEN + 1];
    char abbr[MAX_ABBR_LEN + 1];
    char abbr_alt[MAX_ABBR_LEN + 1];
    size_t letters = 0;
    size_t digits = 0;
    size_t spaces = 0;
    size_t punctuation = 0;
    size_t other = 0;
    size_t stop_count = 0;
    size_t tokens_total = 0;
    size_t tokens_skipped = 0;
    int text_truncated = 0;
    int stops_truncated = 0;

    printf("Enter organization or project name:\n");
    if (tp_read_line(text, sizeof(text), &text_truncated) != TP_OK)
    {
        printf("Input error.\n");
        return 1;
    }
    if (text_truncated)
    {
        printf("Warning: input text exceeded %d chars and was truncated.\n",
            MAX_TEXT_LEN);
    }

    printf("Enter stop words separated by comma (or press Enter):\n");
    if (tp_read_line(raw_stops, sizeof(raw_stops), &stops_truncated) != TP_OK)
    {
        printf("Input error.\n");
        return 1;
    }
    if (stops_truncated)
    {
        printf("Warning: stop words list exceeded %d chars and was truncated.\n",
            MAX_STOPWORDS_STR_LEN);
    }

    if (tp_count_char_stats(
        text, &letters, &digits, &spaces, &punctuation, &other) != TP_OK)
    {
        printf("Error: failed to count character statistics.\n");
        return 1;
    }

    if (tp_parse_stop_words(raw_stops, stop_words, &stop_count) != TP_OK)
    {
        printf("Error: stop words limit exceeded.\n");
        return 1;
    }

    int status = tp_build_abbreviation(
        text,
        stop_words,
        stop_count,
        abbr,
        sizeof(abbr),
        &tokens_total,
        &tokens_skipped);
    if (status == TP_ERR_OVERFLOW)
    {
        printf("Error: output buffer is too small for the abbreviation.\n");
        return 1;
    }
    if (status != TP_OK)
    {
        printf("Error: failed to build abbreviation.\n");
        return 1;
    }

    printf("\nSource text: \"%s\"\n", text);
    printf("Char stats -> letters: %zu, digits: %zu, spaces: %zu, punct: %zu, other: %zu\n",
        letters, digits, spaces, punctuation, other);
    printf("Tokens found: %zu, skipped (stop words): %zu\n",
        tokens_total, tokens_skipped);

    if (abbr[0] == '\0')
    {
        printf("Abbreviation: <empty>\n");
    }
    else
    {
        printf("Abbreviation: %s\n", abbr);
    }

    if (tp_build_abbreviation_alt(text, raw_stops, abbr_alt, sizeof(abbr_alt)) == TP_OK)
    {
        if (strcmp(abbr, abbr_alt) == 0)
        {
            printf("Cross-check (alternative algorithm): OK\n");
        }
        else
        {
            printf("Cross-check (alternative algorithm): MISMATCH (%s)\n", abbr_alt);
        }
    }

    return 0;
}