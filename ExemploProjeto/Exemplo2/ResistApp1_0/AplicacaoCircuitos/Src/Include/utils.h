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
| * Ficheiro:     utils.h                                                     |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Contém funções de suporte e/ou                              |
|                 funcionalidades específicas do projeto.                     | 
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>
#include <stddef.h>
#include "app_state.h"

// Define a lingua "global" para mensagens internas do utils (parse/errors/press-enter)
void utils_set_lang(Language lang);

bool read_line(char *buf, size_t max);

int read_int_range(const char *prompt, int min, int max);
double read_double_range(const char *prompt, double min, double max);

int read_int(const char *prompt);
double read_double(const char *prompt);

void press_enter_to_continue(void);

int read_int0(void);
double read_double0(void);
void ensure_data_dir_exists(void);

#endif
