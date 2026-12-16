/*
 _____________________________________________________________________________
|                _____           _     _                                      |  
|               |  __ \         (_)   | |     /\                              |
|               | |__) |___  ___ _ ___| |_   /  \   _ __  _ __                |
|               |  _  // _ \/ __| / __| __| / /\ \ | '_ \| '_ \               |
|               | | \ \  __/\__ \ \__ \ |_ / ____ \| |_) | |_) |              |
|               |_|  \_\___||___/_|___/\__/_/    \_\ .__/| .__/               |
|                                                  | |   | |                  |
|                                                  |_|   |_|                  |
|_____________________________________________________________________________| 
| * Ficheiro:     utils.c                                                     |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Funções utilitárias da aplicação: gestão de idioma,         | 
|                 leitura e validação de input, conversões e gestão de        |
|                 diretórios/ficheiros.                                       |
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#include "utils.h"
#include "constants.h"
#include "lang.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <ctype.h>
#include <limits.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

// ------------------------------------------------------------------
// NOTA :
// O "utils" faz a leitura robusta de inteiros/doubles.
// As mensagens de erro precisam ser bilingues, mas aqui nao temos "st".
// Solucao simples: guardamos a lingua atual num estado global do utils,
// atualizada pelo menu quando o utilizador troca de idioma.
// ------------------------------------------------------------------

static Language g_lang = LANG_PT;

void utils_set_lang(Language lang) {
    g_lang = lang;
}

static const char* msg_pten(const char *pt, const char *en) {
    return (g_lang == LANG_PT) ? pt : en;
}

bool read_line(char *buf, size_t max) {
    if (!fgets(buf, (int)max, stdin)) return false;
    size_t n = strlen(buf);
    if (n && buf[n-1] == '\n') buf[n-1] = '\0';
    return true;
}

static bool parse_int(const char *s, int *out) {
    errno = 0;
    char *end = NULL;
    long v = strtol(s, &end, 10);
    if (errno != 0) return false;
    while (end && *end && isspace((unsigned char)*end)) end++;
    if (!end || *end != '\0') return false;
    if (v < INT_MIN || v > INT_MAX) return false;

    *out = (int)v;
    return true;
}

static bool parse_double(const char *s, double *out) {
    errno = 0;
    char *end = NULL;
    double v = strtod(s, &end);
    if (errno != 0) return false;
    while (end && *end && isspace((unsigned char)*end)) end++;
    if (!end || *end != '\0') return false;
    *out = v;
    return true;
}

int read_int(const char *prompt) {
    char buf[128];
    int v;
    for (;;) {
        if (prompt) printf("%s", prompt);
        if (!read_line(buf, sizeof(buf))) continue;
        if (parse_int(buf, &v)) return v;
        printf("%s\n", msg_pten("Numero invalido. Tenta novamente.", "Invalid number. Try again."));
    }
}

double read_double(const char *prompt) {
    char buf[128];
    double v;
    for (;;) {
        if (prompt) printf("%s", prompt);
        if (!read_line(buf, sizeof(buf))) continue;
        if (parse_double(buf, &v)) return v;
        printf("%s\n", msg_pten("Numero invalido. Tenta novamente.", "Invalid number. Try again."));
    }
}

int read_int_range(const char *prompt, int min, int max) {
    for (;;) {
        int v = read_int(prompt);
        if (v >= min && v <= max) return v;
        printf(msg_pten("Fora do intervalo (%d..%d). Tenta novamente.\n",
                        "Out of range (%d..%d). Try again.\n"), min, max);
    }
}

double read_double_range(const char *prompt, double min, double max) {
    for (;;) {
        double v = read_double(prompt);
        if (v >= min && v <= max) return v;
        printf(msg_pten("Fora do intervalo (%.3f..%.3f). Tenta novamente.\n",
                        "Out of range (%.3f..%.3f). Try again.\n"), min, max);
    }
}

void press_enter_to_continue(void) {
    printf("%s", msg_pten("Prima Enter para continuar...", "Press ENTER to continue..."));
    char tmp[8];
    read_line(tmp, sizeof(tmp));
}

int read_int0(void) {
    return read_int(NULL);
}

double read_double0(void) {
    return read_double(NULL);
}

void ensure_data_dir_exists(void) {
#ifdef _WIN32
    _mkdir(DATA_DIR);
#else
    mkdir(DATA_DIR, 0777);
#endif
}