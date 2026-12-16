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
| * Ficheiro:     splash.c                                                    |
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
#include "splash.h"
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
  #include <windows.h>
  #define sleep_ms(x) Sleep((DWORD)(x))
  static void clear_screen(void) { system("cls"); }
#else
  #include <unistd.h>
  #define sleep_ms(x) usleep((useconds_t)((x) * 1000))
  static void clear_screen(void) { system("clear"); }
#endif

static const char *logo[] = {
    "=======================================",
    "           R E S I S T A P P           ",
    "=======================================",
    "",
    "        What you resist, persists      ",
    NULL
};

void splash_show(void) {
    int logo_lines = 0;
    while (logo[logo_lines] != NULL) logo_lines++;

    const int screen_height = 24;
    int target = (screen_height - logo_lines) / 2;
    if (target < 0) target = 0;

    for (int start_line = 0; start_line <= target; start_line++) {
        clear_screen();

        for (int i = 0; i < start_line; i++) puts("");

        for (int i = 0; i < logo_lines; i++) puts(logo[i]);

        sleep_ms(80);
    }

    sleep_ms(900);

    for (int fade = logo_lines; fade >= 0; fade--) {
        clear_screen();
        for (int i = 0; i < fade; i++) puts(logo[i]);
        sleep_ms(120);
    }

    clear_screen();
}
