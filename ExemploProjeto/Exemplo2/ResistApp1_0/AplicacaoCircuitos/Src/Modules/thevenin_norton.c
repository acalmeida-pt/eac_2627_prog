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
| * Ficheiro:     thevenin_norton.c                                           |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Calculo de equivalente Thevenin/Norton                      |
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#include "thevenin_norton.h"
#include "utils.h"
#include "lang.h"
#include "report.h"

#include <stdio.h>
#include <math.h>


static const char* s_pt(const AppState *st, const char *pt, const char *en) {
    return (st && st->lang == LANG_PT) ? pt : en;
}

void thevenin_norton_menu(AppState *st) {
    if (!st) return;

    printf("\n--- %s ---\n", s_pt(st, "Thevenin / Norton", "Thevenin / Norton"));

    // ---------------- Entradas ----------------
    // Voc = tensao em circuito aberto
    // Isc = corrente em curto-circuito
    double Voc = read_double_range(
        s_pt(st, "Voc (V) [tensao em circuito aberto]: ",
                 "Voc (V) [open-circuit voltage]: "),
        -1e9, 1e9
    );

    double Isc = read_double_range(
        s_pt(st, "Isc (A) [corrente de curto-circuito]: ",
                 "Isc (A) [short-circuit current]: "),
        -1e9, 1e9
    );

    // Evitar divisao por zero (e valores demasiado pequenos que explodem a resistencia)
    const double EPS = 1e-12;
    if (fabs(Isc) < EPS) {
        printf("%s\n", s_pt(st,
            "Erro: Isc nao pode ser 0 (ou muito perto de 0).",
            "Error: Isc cannot be 0 (or too close to 0)."
        ));
        return;
    }

    // ---------------- Calculos ----------------
    // Modelo simples:
    //   Vth = Voc
    //   Rth = |Voc / Isc|
    //   In  = Isc
    //   Rn  = Rth
    double Rth = fabs(Voc / Isc);
    double Vth = Voc;
    double In  = Isc;
    double Rn  = Rth;

    // ---------------- Saida no ecrã  ----------------
    printf("%s\n", s_pt(st,
        "Dados medidos/assumidos:",
        "Measured/assumed data:"
    ));
    printf("  Voc = %.6g V\n", Voc);
    printf("  Isc = %.6g A\n", Isc);

    printf("\n%s\n", s_pt(st,
        "Formulas (equivalentes):",
        "Formulas (equivalents):"
    ));
    printf("  Vth = Voc\n");
    printf("  Rth = |Voc / Isc|\n");
    printf("  In  = Isc\n");
    printf("  Rn  = Rth\n");

    printf("\n%s\n", s_pt(st,
        "Resultados:",
        "Results:"
    ));
    printf("  Rth = %.6g ohm\n", Rth);
    printf("  Vth = %.6g V\n", Vth);
    printf("  In  = %.6g A\n", In);
    printf("  Rn  = %.6g ohm\n", Rn);

    // ---------------- Report para PDF ----------------
    report_add_line(st, "--------------------------------");
    report_add_key(st, "REP_SECTION_THENORT");

    // Entradas
    report_add_key_double(st, "REP_VOC_FMT", Voc);
    report_add_key_double(st, "REP_ISC_FMT", Isc);

    // Formulas (linhas neutras: identicas em PT/EN)
    report_add_key(st, "REP_FORMULAS_LABEL");
    report_add_line(st, "Vth = Voc");
    report_add_line(st, "Rth = |Voc / Isc|");
    report_add_line(st, "In  = Isc");
    report_add_line(st, "Rn  = Rth");

    // Resultados
    report_add_key_double(st, "REP_RTH_FMT", Rth);
    report_add_key_double(st, "REP_VTH_FMT", Vth);
    report_add_key_double(st, "REP_IN_FMT", In);
    report_add_key_double(st, "REP_RN_FMT", Rn);

    report_add_line(st, "");
}
