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
| * Ficheiro:     sizing.c                                                    |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Dimensionamento de material - Disjuntores e seccao de cabo  |
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#include "sizing.h"
#include "utils.h"
#include "lang.h"
#include "report.h"

#include <stdio.h>
#include <math.h>

/*
    Dimensionamento:
    - Disjuntor: I = P / V (cosφ ~ 1)
    - Cabo: S = rho * (2*L) * I / dV
*/

static void breaker_calc(AppState *st) {
    printf("\n--- %s ---\n", tr(st, "SZ_BREAKER_TITLE"));

    double P = read_double_range(tr(st, "SZ_ASK_P_W"), 0.0, 1e12);
    double V = read_double_range(tr(st, "SZ_ASK_V_V"), 1e-9, 1e12);

    if (V <= 0.0) {
        printf("%s\n", tr(st, "SZ_ERR_BAD_V"));
        return;
    }

    double I = P / V;

    printf(tr(st, "SZ_OUT_I_EST"), I);
    putchar('\n');

    int calibres[] = {6, 10, 16, 20, 25, 32, 40, 50, 63};
    int best = calibres[8];
    for (int i = 0; i < 9; i++) {
        if (I <= calibres[i]) { best = calibres[i]; break; }
    }

    printf(tr(st, "SZ_OUT_BREAKER_SUG"), best);
    putchar('\n');

    // Report bilingue
    report_add_line(st, "--------------------------------");
    report_add_key(st, "SZ_REP_BREAKER_TITLE");
    report_add_key_double(st, "SZ_REP_P", P);
    report_add_key_double(st, "SZ_REP_V", V);
    report_add_key_double(st, "SZ_REP_I", I);
    report_add_key_int(st, "SZ_REP_BREAKER_SUG", best);
    report_add_line(st, "");
}

static void cable_calc(AppState *st) {
    printf("\n--- %s ---\n", tr(st, "SZ_CABLE_TITLE"));

    double I = read_double_range(tr(st, "SZ_ASK_I_A"), 0.0, 1e9);
    double L = read_double_range(tr(st, "SZ_ASK_L_M"), 0.0, 1e9);
    double V = read_double_range(tr(st, "SZ_ASK_V_V"), 1e-9, 1e12);
    double pct = read_double_range(tr(st, "SZ_ASK_DROP_PCT"), 1e-9, 100.0);

    if (V <= 0.0 || pct <= 0.0) {
        printf("%s\n", tr(st, "SZ_ERR_BAD_DATA"));
        return;
    }

    double dV = V * (pct / 100.0);

    double rho = 0.0175; // cobre
    double S = (rho * (2.0 * L) * I) / dV; // mm²

    printf(tr(st, "SZ_OUT_S_MIN"), S);
    putchar('\n');

    double std[] = {1.5, 2.5, 4, 6, 10, 16, 25, 35, 50, 70, 95, 120};
    double best = std[11];
    for (int i2 = 0; i2 < 12; i2++) {
        if (S <= std[i2]) { best = std[i2]; break; }
    }

    printf(tr(st, "SZ_OUT_S_SUG"), best);
    putchar('\n');

    // Report bilingue
    report_add_line(st, "--------------------------------");
    report_add_key(st, "SZ_REP_CABLE_TITLE");
    report_add_key_double(st, "SZ_REP_I_IN", I);
    report_add_key_double(st, "SZ_REP_L_IN", L);
    report_add_key_double(st, "SZ_REP_V_IN", V);
    report_add_key_double(st, "SZ_REP_DROP_IN", pct);
    report_add_key_double(st, "SZ_REP_S_MIN", S);
    report_add_key_double(st, "SZ_REP_S_SUG", best);
    report_add_line(st, "");
}

void sizing_menu(AppState *st) {
    if (!st) return;

    printf("\n--- %s ---\n", tr(st, "SZ_TITLE"));
    printf("1) %s\n", tr(st, "SZ_OP_BREAKER"));
    printf("2) %s\n", tr(st, "SZ_OP_CABLE"));

    int op = read_int_range(tr(st, "GEN_CHOICE"), 1, 2);

    if (op == 1) breaker_calc(st);
    else cable_calc(st);
}
