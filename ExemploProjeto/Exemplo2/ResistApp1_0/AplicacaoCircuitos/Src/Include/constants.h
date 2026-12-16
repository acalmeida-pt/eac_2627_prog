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
| * Ficheiro:     constants.h                                                 |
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
#ifndef CONSTANTS_H
#define CONSTANTS_H

#define MAX_RESISTORS 64
#define MAX_NODES     32
#define MAX_MESH      32

#define DATA_DIR      "data"

// ---- Sinais ----
#define SIG_WIDTH   80
#define SIG_HEIGHT  21
#define SIG_FPS     30

#define PATH_MAX_LEN 260
#define MAX_SIGNALS  10
#define SIGNAL_TEXT_MAX 900

// ---- Colorcode (historico para PDF) ----
#ifndef MAX_CC_DRAWINGS
#define MAX_CC_DRAWINGS 8
#endif

// Texto por cada conversao de codigo de cores
#ifndef CC_TEXT_MAX
#define CC_TEXT_MAX 220
#endif

#endif
