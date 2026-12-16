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
| * Ficheiro:     signalgen.c                                                 |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Gera visualizacao ASCII ou LIVE (ncurses)                   |
|                 Gera grafico PNG via gnuplot                                | 
|                 Guarda texto + png no AppState para o PDF                   |
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/

#include "signalgen.h"
#include "utils.h"
#include "report.h"
#include "lang.h"
#include "signal_plot.h"
#include "signal_live.h"
#include "constants.h"
#include "app_state.h"

#include <stdio.h>
#include <math.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// ---------------- funcoes de onda (para ASCII preview) ----------------

static double wave_sine(double t, double A, double f) {
    return A * sin(2.0 * M_PI * f * t);
}

static double wave_square(double t, double A, double f) {
    double s = sin(2.0 * M_PI * f * t);
    return (s >= 0.0) ? A : -A;
}

static double wave_triangle(double t, double A, double f) {
    // Triangular simples via fmod (normaliza num periodo 0..1)
    double T = 1.0 / f;
    double x = fmod(t, T) / T;                     // 0..1
    double y = (x < 0.5) ? (4*x - 1) : (-4*x + 3); // -1..1
    return A * y;
}

// ---------------- oscilloscope ASCII (horizontal, em grelha) ----------------
//
// 
//  - Tempo no eixo X (horizontal)
//  - Amplitude no eixo Y (vertical)
//  - Desenha 2 periodos 
//  - Desenha eixo 0V


static int y_to_row(double yy, double A, int H) {
    if (yy > A) yy = A;
    if (yy < -A) yy = -A;
    double norm = (A - yy) / (2.0 * A); 
    int row = (int)lround(norm * (H - 1));
    if (row < 0) row = 0;
    if (row >= H) row = H - 1;
    return row;
}

static void plot_ascii(double (*wave)(double,double,double), double A, double f) {
    const int W = SIG_WIDTH;
    const int H = SIG_HEIGHT;

    if (W < 20 || H < 7) return;
    if (A <= 0.0) A = 1.0;
    if (f <= 0.0) f = 1.0;

    double T = 1.0 / f;
    double span = 2.0 * T;
    double dt = span / (double)(W - 1);

    char grid[SIG_HEIGHT][SIG_WIDTH + 1];

    for (int r = 0; r < H; r++) {
        for (int c = 0; c < W; c++) grid[r][c] = ' ';
        grid[r][W] = '\0';
    }

    int mid = H / 2;
    for (int c = 0; c < W; c++) grid[mid][c] = '-';

    int prev_row = -1;
    for (int x = 0; x < W; x++) {
        double t  = x * dt;
        double yy = wave(t, A, f);

        int row = y_to_row(yy, A, H);

        grid[row][x] = '*';

        if (prev_row >= 0 && prev_row != row) {
            int r0 = prev_row, r1 = row;
            if (r0 > r1) { int tmp = r0; r0 = r1; r1 = tmp; }
            for (int r = r0; r <= r1; r++) {
                if (grid[r][x] == ' ') grid[r][x] = '*';
            }
        }

        prev_row = row;
    }

    for (int r = 0; r < H; r++) puts(grid[r]);
}


// ---------------- texto padrao para guardar no PDF ----------------

static const char* tr_lang_local(const AppState *st, Language lang, const char *key) {
    AppState tmp = *st;
    tmp.lang = lang;
    return tr(&tmp, key);
}

static void build_signal_text_lang(const AppState *st, Language lang,
                                   int op, double A, double f, double T,
                                   char *out, size_t out_sz) {
    const char *type =
        (op == 1) ? tr_lang_local(st, lang, "REP_SIG_SIN") :
        (op == 2) ? tr_lang_local(st, lang, "REP_SIG_SQR") :
                    tr_lang_local(st, lang, "REP_SIG_TRI");

    snprintf(out, out_sz,
             "%s\n"
             "%s: %s\n"
             "%s: %.6g\n"
             "%s: %.6g\n"
             "%s: %.6g\n",
             tr_lang_local(st, lang, "REP_SECTION_SIGNAL"),
             tr_lang_local(st, lang, "REP_SIG_TYPE"), type,
             tr_lang_local(st, lang, "REP_AMP"), A,
             tr_lang_local(st, lang, "REP_FREQ"), f,
             tr_lang_local(st, lang, "REP_PER"), T);
}

// ---------------- menu ----------------

void signalgen_menu(AppState *st) {
    if (!st) return;

    printf("\n--- %s ---\n", tr(st, "SIG_MENU_TITLE"));
    printf("1) %s\n", tr(st, "SIG_SINE"));
    printf("2) %s\n", tr(st, "SIG_SQUARE"));
    printf("3) %s\n", tr(st, "SIG_TRI"));
    printf("%s", tr(st, "SIG_CHOICE"));
    int op = read_int0();

    if (op < 1 || op > 3) {
        printf("%s\n", tr(st, "SIG_BAD_OPT"));
        return;
    }

    // Limite de sinais guardados
    if (st->signal_count >= MAX_SIGNALS) {
        printf("%s\n", tr(st, "SIG_LIMIT"));
        return;
    }

    printf("%s", tr(st, "SIG_ASK_A"));
    double A = read_double0();
    if (A <= 0.0) A = 1.0;

    printf("%s", tr(st, "SIG_ASK_F"));
    double f = read_double0();
    if (f <= 0.0) f = 1.0;

    double T = 1.0 / f;

    printf("%s %.6f\n", tr(st, "SIG_T"), T);

    // Escolha do modo de visualizacao
    printf("\n%s\n", tr(st, "SIG_MODE_TITLE"));
    printf("1) %s\n", tr(st, "SIG_MODE_ASC"));
    printf("2) %s\n", tr(st, "SIG_MODE_LIVE"));
    printf("%s", tr(st, "SIG_CHOICE"));
    int mode = read_int0();

    if (mode == 2) {
        // modo LIVE com ncurses
        signal_live_run(st->lang, op, A, f);
    } else {
        // preview ASCII (horizontal)
        printf("\n%s\n", tr(st, "SIG_ASC_PRE"));

        if (op == 1) plot_ascii(wave_sine, A, f);
        else if (op == 2) plot_ascii(wave_square, A, f);
        else plot_ascii(wave_triangle, A, f);
    }

    // --- Gerar PNG UMA vez ---
    int ok = signal_plot_to_png(st, op, A, f);
    if (!ok) {
        printf("%s\n", tr(st, "SIG_PNG_FAIL"));
        // Mesmo falhando o PNG, ainda guardamos o texto para o PDF.
        st->signal_png[st->signal_count][0] = '\0';
    } else {
        printf("%s\n", tr(st, "SIG_PNG_OK"));
    }

    // --- Guardar bloco de texto do sinal (para PDF) ---
    // Guardar texto do sinal nas DUAS linguas, para o PDF nao misturar idiomas
    char txt_pt[SIGNAL_TEXT_MAX];
    char txt_en[SIGNAL_TEXT_MAX];
    build_signal_text_lang(st, LANG_PT, op, A, f, T, txt_pt, sizeof(txt_pt));
    build_signal_text_lang(st, LANG_EN, op, A, f, T, txt_en, sizeof(txt_en));
    snprintf(st->signal_text_pt[st->signal_count], SIGNAL_TEXT_MAX, "%s", txt_pt);
    snprintf(st->signal_text_en[st->signal_count], SIGNAL_TEXT_MAX, "%s", txt_en);

    // --- Incrementar count APENAS aqui (mantem alinhamento texto<->png) ---
    st->signal_count++;

    // --- Report geral (texto corrido) ---
    // Report (bilingue e consistente)
    report_add_line(st, "--------------------------------");
    report_add_key(st, "REP_SECTION_SIGNAL");

    {
        const char *type_pt =
            (op == 1) ? tr_lang_local(st, LANG_PT, "REP_SIG_SIN") :
            (op == 2) ? tr_lang_local(st, LANG_PT, "REP_SIG_SQR") :
                        tr_lang_local(st, LANG_PT, "REP_SIG_TRI");

        const char *type_en =
            (op == 1) ? tr_lang_local(st, LANG_EN, "REP_SIG_SIN") :
            (op == 2) ? tr_lang_local(st, LANG_EN, "REP_SIG_SQR") :
                        tr_lang_local(st, LANG_EN, "REP_SIG_TRI");

        char pt[256], en[256];

        snprintf(pt, sizeof(pt), "%s: %s", tr_lang_local(st, LANG_PT, "REP_SIG_TYPE"), type_pt);
        snprintf(en, sizeof(en), "%s: %s", tr_lang_local(st, LANG_EN, "REP_SIG_TYPE"), type_en);
        report_add_line2(st, pt, en);

        snprintf(pt, sizeof(pt), "%s: %.6g", tr_lang_local(st, LANG_PT, "REP_AMP"), A);
        snprintf(en, sizeof(en), "%s: %.6g", tr_lang_local(st, LANG_EN, "REP_AMP"), A);
        report_add_line2(st, pt, en);

        snprintf(pt, sizeof(pt), "%s: %.6g", tr_lang_local(st, LANG_PT, "REP_FREQ"), f);
        snprintf(en, sizeof(en), "%s: %.6g", tr_lang_local(st, LANG_EN, "REP_FREQ"), f);
        report_add_line2(st, pt, en);

        snprintf(pt, sizeof(pt), "%s: %.6g", tr_lang_local(st, LANG_PT, "REP_PER"), T);
        snprintf(en, sizeof(en), "%s: %.6g", tr_lang_local(st, LANG_EN, "REP_PER"), T);
        report_add_line2(st, pt, en);

        report_add_line(st, "");
    }
}
