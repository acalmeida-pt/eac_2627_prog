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
| * Ficheiro:     lang_prompt.c                                               |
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
#include "lang_prompt.h"
#include <stdio.h>

static void flush_line(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

Language prompt_language_cli(void) {
    while (1) {
        printf("Choose language / Escolha o idioma:\n");
        printf("  1) Portugues\n");
        printf("  2) English\n");
        printf("> ");

        int c = getchar();
        if (c == EOF) return LANG_EN; 

        flush_line();

        if (c == '1') return LANG_PT;
        if (c == '2') return LANG_EN;

        printf("\nInvalid option / Opcao invalida.\n\n");
    }
}
