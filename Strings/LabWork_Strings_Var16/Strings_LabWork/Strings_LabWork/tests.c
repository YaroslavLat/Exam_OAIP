/*
 * Данная лабораторная работа была удалена с ноутбука, восстановлена и написана
 * с нуля с помощью Gemini. Да, здесь везде вайб-код, но зато можно быстро
 * сориентироваться. Оригинальный код ЛР был удален. ЛР была защищена на 8 из 10,
 * группа 651001.
 *
 * Автоматический набор тестов для Варианта 16 ("Аббревиатура из слов").
 * Без struct, enum и динамической памяти.
 */
#include "text_processing.h"

#include <stdio.h>
#include <string.h>

static int run_case(
    const char* name,
    const char* text,
    const char* raw_stops,
    const char* expected)
{
    char stops[MAX_TOKENS][MAX_TOKEN_LEN + 1];
    char out[MAX_ABBR_LEN + 1];
    char out_alt[MAX_ABBR_LEN + 1];
    size_t stop_count = 0;

    if (tp_parse_stop_words(raw_stops, stops, &stop_count) != TP_OK)
    {
        printf("[FAIL] %s: parse stop words failed\n", name);
        return 0;
    }
    if (tp_build_abbreviation(text, stops, stop_count, out, sizeof(out), NULL, NULL) != TP_OK)
    {
        printf("[FAIL] %s: build failed\n", name);
        return 0;
    }
    if (tp_build_abbreviation_alt(text, raw_stops, out_alt, sizeof(out_alt)) != TP_OK)
    {
        printf("[FAIL] %s: alt build failed\n", name);
        return 0;
    }
    if (strcmp(out, expected) != 0 || strcmp(out, out_alt) != 0)
    {
        printf("[FAIL] %s: got \"%s\" (alt \"%s\"), expected \"%s\"\n",
            name, out, out_alt, expected);
        return 0;
    }
    printf("[PASS] %s -> \"%s\"\n", name, out);
    return 1;
}

int StartTests()
{
    int passed = 0;
    int total = 0;

    ++total;
    passed += run_case(
        "Normal case",
        "Belarusian State University of Informatics and Radioelectronics",
        "of,and",
        "BSUIR");

    ++total;
    passed += run_case(
        "All stop words",
        "of and the in",
        "of, and, the, in",
        "");

    ++total;
    passed += run_case(
        "Hyphen between parts",
        "State-owned Research-and-Development Center",
        "and",
        "SORDC");

    ++total;
    passed += run_case(
        "Repeated spaces",
        "   First    of   the   Second   ",
        "of, the",
        "FS");

    ++total;
    passed += run_case(
        "Digits at start of token",
        "2nd Division of 3D Graphics",
        "of",
        "2D3G");

    ++total;
    passed += run_case(
        "Case-insensitive stop words",
        "Ministry OF Defense And Security",
        "of,AND",
        "MDS");

    ++total;
    passed += run_case(
        "Empty input",
        "",
        "of,and",
        "");

    ++total;
    {
        char stops[MAX_TOKENS][MAX_TOKEN_LEN + 1];
        char small_buf[3];
        size_t stop_count = 0;
        tp_parse_stop_words("", stops, &stop_count);
        int st = tp_build_abbreviation(
            "One Two Three", stops, stop_count, small_buf, sizeof(small_buf), NULL, NULL);
        if (st == TP_ERR_OVERFLOW && small_buf[0] == '\0')
        {
            printf("[PASS] Buffer overflow protection\n");
            ++passed;
        }
        else
        {
            printf("[FAIL] Buffer overflow protection\n");
        }
    }

    printf("\nResult: %d/%d tests passed.\n", passed, total);
    return (passed == total) ? 0 : 1;
}