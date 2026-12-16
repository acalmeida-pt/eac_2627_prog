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
| * Ficheiro:     report.c                                                    |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Construção do texto do relatório                            | 
|                 (acumulação por sessão) para exportação em PDF.             |
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#include "report.h"
#include "lang.h"
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

// ---------------- helpers internos ----------------

static void append_to(char *dst, size_t dst_sz, const char *line) {
    if (!dst || !line) return;

    size_t cur = strlen(dst);
    size_t add = strlen(line);

    // +2 para '\n' e '\0'
    if (cur + add + 2 >= dst_sz) return;

    memcpy(dst + cur, line, add);
    dst[cur + add] = '\n';
    dst[cur + add + 1] = '\0';
}

static const char* tr_lang(const AppState *st, Language lang, const char *key) {
    // Não mexe no estado real; usa cópia local só para tradução
    AppState tmp = *st;
    tmp.lang = lang;
    return tr(&tmp, key);
}

static void add_fmt_to(char *dst, size_t dst_sz, const char *fmt, ...) {
    char buf[256];

    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);

    append_to(dst, dst_sz, buf);
}

// ---------------- API pública ----------------

void report_clear(AppState *st) {
    if (!st) return;

    st->report_pt[0] = '\0';
    st->report_en[0] = '\0';

    // opcional: limpar historico do codigo de cores
    st->cc_draw_count = 0;
    for (int i = 0; i < MAX_CC_DRAWINGS; i++) {
        st->cc_draw_band_count[i] = 0;
        for (int j = 0; j < 5; j++) st->cc_draw_band_index[i][j] = -1;
        st->cc_draw_text_pt[i][0] = '\0';
        st->cc_draw_text_en[i][0] = '\0';

    }

    // compatibilidade
    st->cc_has_drawing = 0;
    st->cc_band_count = 0;
    for (int j = 0; j < 5; j++) st->cc_band_index[j] = -1;
}

void report_add_line(AppState *st, const char *line) {
    if (!st || !line) return;

    // linha raw: vai igual para os dois
    append_to(st->report_pt, sizeof(st->report_pt), line);
    append_to(st->report_en, sizeof(st->report_en), line);
}

void report_add_line2(AppState *st, const char *line_pt, const char *line_en) {
    if (!st) return;
    if (line_pt) append_to(st->report_pt, sizeof(st->report_pt), line_pt);
    if (line_en) append_to(st->report_en, sizeof(st->report_en), line_en);
}

void report_add_key(AppState *st, const char *key) {
    if (!st || !key) return;

    append_to(st->report_pt, sizeof(st->report_pt), tr_lang(st, LANG_PT, key));
    append_to(st->report_en, sizeof(st->report_en), tr_lang(st, LANG_EN, key));
}

void report_add_key_double(AppState *st, const char *key_fmt, double v) {
    if (!st || !key_fmt) return;

    add_fmt_to(st->report_pt, sizeof(st->report_pt), tr_lang(st, LANG_PT, key_fmt), v);
    add_fmt_to(st->report_en, sizeof(st->report_en), tr_lang(st, LANG_EN, key_fmt), v);
}

void report_add_key_int(AppState *st, const char *key_fmt, int v) {
    if (!st || !key_fmt) return;

    add_fmt_to(st->report_pt, sizeof(st->report_pt), tr_lang(st, LANG_PT, key_fmt), v);
    add_fmt_to(st->report_en, sizeof(st->report_en), tr_lang(st, LANG_EN, key_fmt), v);
}
