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
| * Ficheiro:     app_state.c                                                 |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Inicialização e configuração do estado global               |
|                 da aplicação (valores por defeito).                         |
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/

#include "app_state.h"
#include <string.h>

void appstate_init(AppState *st) {
    if (!st) return;

    memset(st, 0, sizeof(*st));

    // Por defeito: PT
    st->lang = LANG_PT;

    st->logged_in = false;
    st->name[0] = '\0';
    st->number[0] = '\0';

    st->last_resistor_count = 0;

    st->report_pt[0] = '\0';
st->report_en[0] = '\0';


    // sinais
    st->signal_count = 0;
    for (int i = 0; i < MAX_SIGNALS; i++) {
    st->signal_text_pt[i][0] = '\0';
    st->signal_text_en[i][0] = '\0';
    st->signal_png[i][0]  = '\0';
}


    // colorcode historico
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
