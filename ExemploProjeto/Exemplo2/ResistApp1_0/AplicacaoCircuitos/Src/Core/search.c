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
| * Ficheiro:     search.c                                                    |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Menu de pesquisa de componentes no Mouser:                  |
|                 lê a query do utilizador, constrói o URL e abre             |
|                 automaticamente no browser (Windows/Linux).                 |
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#include "search.h"
#include "utils.h"
#include "lang.h"

#include <stdio.h>
#include <stdlib.h>   // <-- system()
#include <string.h>

/*
    Pesquisa Mouser:
    - O utilizador introduz texto
    - Ao carregar ENTER, o browser abre automaticamente
*/

static void open_url_in_browser(const char *url) {
#ifdef _WIN32
    char cmd[512];
    snprintf(cmd, sizeof(cmd), "start \"\" \"%s\"", url);
    system(cmd);
#else
    // fallback genérico (Linux / WSL)
    char cmd[512];
    snprintf(cmd, sizeof(cmd), "xdg-open \"%s\" &", url);
    system(cmd);
#endif
}

void search_menu(AppState *st) {
    if (!st) return;

    char query[128];
    char url[256];

    printf("\n--- %s ---\n", tr(st, "SEARCH_TITLE"));
    printf("%s", tr(st, "SEARCH_ASK"));

    if (!read_line(query, sizeof(query))) {
        printf("%s\n", tr(st, "SEARCH_ERR_INPUT"));
        return;
    }

    if (query[0] == '\0') {
        printf("%s\n", tr(st, "SEARCH_ERR_EMPTY"));
        return;
    }

    snprintf(url, sizeof(url),
             "https://www.mouser.com/c/?q=%s", query);

    printf("%s\n", tr(st, "SEARCH_OPENING"));
    open_url_in_browser(url);
}