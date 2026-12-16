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
| * Ficheiro:     menu.c                                                      |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Implementação do menu principal                             |
|                 e encaminhamento para os módulos funcionais.                | 
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#include "menu.h"
#include "lang.h"
#include "utils.h"
#include "resistors.h"
#include "colorcode.h"
#include "nodal.h"
#include "mesh.h"
#include "thevenin_norton.h"
#include "signalgen.h"
#include "sizing.h"
#include "search.h"
#include "pdf.h"
#include <stdio.h>

/*
 * Ciclo principal do menu (interface em linha de comandos).
 *
 * Implementa um loop de interação: mostra opções traduzidas, lê a escolha do utilizador
 * e despacha para o módulo correspondente (resistencias, análises, sinais, relatórios, etc.).
 */
void menu_loop(AppState *st) {
    int op = -1;

    while (op != 0) {

        printf("\n%s", tr(st, "MENU_MAIN"));

        op = read_int(NULL);

        switch (op) {
            case 1:
                resistors_menu(st);
                press_enter_to_continue();
                break;

            case 2:
                colorcode_menu(st);
                press_enter_to_continue();
                break;

            case 3: {
                int aop = -1;
                do {
                    printf("\n%s", tr(st, "SUBMENU_ANALYSIS"));
                    aop = read_int(NULL);

                    if (aop == 1) {
                        nodal_menu(st);
                        press_enter_to_continue();
                    } else if (aop == 2) {
                        mesh_menu(st);
                        press_enter_to_continue();
                    } else if (aop != 0) {
                        printf("%s\n", tr(st, "INVALID"));
                    }
                } while (aop != 0);
                break;
            }

            case 4:
                thevenin_norton_menu(st);
                press_enter_to_continue();
                break;

            case 5:
                signalgen_menu(st);
                press_enter_to_continue();
                break;

            case 6:
                sizing_menu(st);
                press_enter_to_continue();
                break;

            case 7:
                search_menu(st);
                press_enter_to_continue();
                break;

            case 8:
                pdf_generate_report(st);
                press_enter_to_continue();
                break;

            case 9:
                st->lang = (st->lang == LANG_PT) ? LANG_EN : LANG_PT;
                utils_set_lang(st->lang);
                printf("%s\n", tr(st, "LANG_CHANGED"));
                press_enter_to_continue();
                break;

            case 0:
                printf("%s\n", tr(st, "BYE"));
                break;

            default:
                printf("%s\n", tr(st, "INVALID"));
                press_enter_to_continue();
                break;
        }
    }
}
