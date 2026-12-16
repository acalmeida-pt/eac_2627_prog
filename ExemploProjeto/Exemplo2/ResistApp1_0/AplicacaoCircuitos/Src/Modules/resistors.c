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
| * Ficheiro:     resistors.c                                                 |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Calculo de resistencias em serie e paralelo                 |
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#include "resistors.h"
#include "utils.h"
#include "lang.h"
#include "report.h"
#include "constants.h"

#include <stdio.h>

/*
  Série: Req = R1 + R2 + ... + Rn
*/
double req_series(const double *R, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) sum += R[i];
    return sum;
}

/*
  Paralelo: 1/Req = 1/R1 + 1/R2 + ...
  Nota: se alguma resistência for 0, dá curto-circuito -> Req = 0
*/
double req_parallel(const double *R, int n) {
    double inv = 0.0;
    for (int i = 0; i < n; i++) {
        if (R[i] == 0.0) return 0.0;
        inv += 1.0 / R[i];
    }
    return (inv == 0.0) ? 0.0 : 1.0 / inv;
}

void resistors_menu(AppState *st) {
    if (!st) return;

    printf("\n--- %s ---\n", tr(st, "RES_TITLE"));

    int n = read_int_range(tr(st, "RES_ASK_COUNT"), 1, MAX_RESISTORS);

    double R[MAX_RESISTORS];

    for (int i = 0; i < n; i++) {
        char prompt[64];
        snprintf(prompt, sizeof(prompt), tr(st, "RES_ASK_RI"), i + 1);

        R[i] = read_double_range(prompt, -1e12, 1e12);

        // Proteção simples: não aceitar resistências negativas
        if (R[i] < 0.0) {
            printf("%s\n", tr(st, "RES_WARN_NEG"));
            R[i] = 0.0;
        }
    }

    double s = req_series(R, n);
    double p = req_parallel(R, n);

    
    printf("%s%.6f %s\n", tr(st, "RES_OUT_SERIES"),   s, tr(st, "UNIT_OHM"));
    printf("%s%.6f %s\n", tr(st, "RES_OUT_PAR"),      p, tr(st, "UNIT_OHM"));

    // Guardar no estado (preserva dados para a sessão)
    st->last_resistor_count = n;
    for (int i = 0; i < n; i++) st->last_resistors[i] = R[i];

    // Guardar no report (para PDF)
    
    report_add_line(st, "--------------------------------");
    report_add_key(st, "REP_SECTION_RESISTORS");

    // Quantidade de resistencias
    report_add_key_int(st, "REP_COUNT_FMT", n);

    // Lista de resistencias (linha neutra: igual em PT/EN)
    {
        char line[128];
        for (int i = 0; i < n; i++) {
            snprintf(line, sizeof(line), "R%d = %.6g ohm", i + 1, R[i]);
            report_add_line(st, line);
        }
    }

    // Resultados
    report_add_key_double(st, "REP_REQ_SERIES_FMT", s);
    report_add_key_double(st, "REP_REQ_PAR_FMT", p);

    report_add_line(st, "");
}

