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
| * Ficheiro:     app_state.h                                                 |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Definições do estado global da aplicação                    | 
|                 (estrutura AppState) e enumerações partilhadas.             |
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#ifndef APP_STATE_H
#define APP_STATE_H

#include <stdbool.h>
#include "constants.h"

typedef enum {
    LANG_PT = 0,
    LANG_EN = 1
} Language;

typedef struct {
    Language lang;

    // Dados do utilizador (login)
    char name[64];
    char number[32];
    bool logged_in;

    // Ultimos valores usados noutros modulos
    double last_resistors[MAX_RESISTORS];
    int last_resistor_count;

    // Relatorio textual (para PDF) - texto "corrido" da sessao
    char report_pt[8192];
    char report_en[8192];


    // ---------------- Signals (texto + png) ----------------
// Guardar texto nas DUAS linguas para o PDF nao misturar idiomas
char signal_text_pt[MAX_SIGNALS][SIGNAL_TEXT_MAX];
char signal_text_en[MAX_SIGNALS][SIGNAL_TEXT_MAX];

char signal_png[MAX_SIGNALS][PATH_MAX_LEN];
int  signal_count;

// ---------------- Colorcode drawings (historico) ----------------
// Guardar resumo nas DUAS linguas
int  cc_draw_count;
int  cc_draw_band_count[MAX_CC_DRAWINGS];
int  cc_draw_band_index[MAX_CC_DRAWINGS][5];

char cc_draw_text_pt[MAX_CC_DRAWINGS][CC_TEXT_MAX];
char cc_draw_text_en[MAX_CC_DRAWINGS][CC_TEXT_MAX];


    // --------- Compatibilidade (codigo antigo) ---------
    // Guarda "o ultimo desenho" para modulos antigos que so sabem 1 resistor.
    int cc_has_drawing;
    int cc_band_count;
    int cc_band_index[5];

} AppState;

void appstate_init(AppState *st);

#endif
