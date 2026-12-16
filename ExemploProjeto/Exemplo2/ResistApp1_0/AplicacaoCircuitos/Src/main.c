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
| * Ficheiro:     main.c                                                      |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Ponto de entrada da aplicação.                              |
|                 Responsável por inicialização do estado, seleção de         |
|                 idioma, autenticação e arranque do menu principal.          | 
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#include "app_state.h"
#include "auth.h"
#include "menu.h"
#include "utils.h"
#include "splash.h"

#include "lang_prompt.h"
/*
 * Função principal (entry-point).
 *
 * A sequência de execução foi organizada para refletir um fluxo típico de uma aplicação
 * de apoio: inicialização de estado, configuração do ambiente (pastas),
 * definição de idioma, autenticação e, por fim, interação via menu.
 
 */
int main (void){
    AppState st;
    appstate_init(&st);

    ensure_data_dir_exists();

    // 1) Splash/capa antes de qualquer UI mais complexa
    splash_show();

    // 2) Escolha do idioma ANTES do login
    st.lang = prompt_language_cli();

    // 3) Sincroniza helpers/prints com o idioma escolhido
    utils_set_lang(st.lang);

    // 4) Login ao iniciar
    auth_login(&st);

    // 5) Menu principal
    menu_loop(&st);

    return 0;
}
