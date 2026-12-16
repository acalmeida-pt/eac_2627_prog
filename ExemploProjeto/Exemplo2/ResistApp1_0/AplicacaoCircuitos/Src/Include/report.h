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
| * Ficheiro:     report.h                                                    |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Interface pública do módulo de relatório.                   |
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#ifndef REPORT_H
#define REPORT_H

#include "app_state.h"

// Limpa o report (PT e EN) + historicos relevantes
void report_clear(AppState *st);

// Linha "raw" (vai para PT e EN tal como está)
void report_add_line(AppState *st, const char *line);

// Linha bilingue (PT/EN) - evita "misturar" idiomas no report
void report_add_line2(AppState *st, const char *line_pt, const char *line_en);

// Linha traduzida por key (vai para PT e EN)
void report_add_key(AppState *st, const char *key);

// Linha traduzida por key + double (ex: "V = %.6g V")
void report_add_key_double(AppState *st, const char *key_fmt, double v);

// Linha traduzida por key + int (ex: "Disjuntor sugerido = %d A")
void report_add_key_int(AppState *st, const char *key_fmt, int v);

#endif
