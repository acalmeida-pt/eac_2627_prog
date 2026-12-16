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
| * Ficheiro:     auth.c                                                      |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Rotinas de autenticação simplificada (nome/ID)              |
|                 e persistência em ficheiro.                                 |
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#include "auth.h"
#include "lang.h"
#include "utils.h"
#include <stdio.h>
#include <string.h>
#include "constants.h"
#include <ctype.h>
/*
 * Nesta versão, o processo de autenticação é intencionalmente simples: o
 * utilizador introduz nome e número (ID), que ficam registados em ficheiros de texto
 * dentro da pasta de dados.
 * - last_user.txt: permite restaurar/consultar o último utilizador
 * - users.csv: cria um histórico de logins
 * Esta abordagem permite demonstrar I/O e persistência sem recorrer a BD/serviços.
 */



static void trim_newline(char *s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n')
        s[len - 1] = '\0';
}

static int is_blank(const char *s) {
    while (*s) {
        if (!isspace((unsigned char)*s))
            return 0;
        s++;
    }
    return 1;
}

/*
 * Valida apenas se os campos não estão vazios (entrada com espaços é considerada vazia).
 * Após login bem sucedido, atualiza o AppState e guarda o utilizador em disco.
 */
void auth_login(AppState *st) {
    if (!st) return;

   
    char buf[128];

    // -------- Nome --------
    while (1) {
        printf("%s", tr(st, "LOGIN_NAME")); 
        if (!fgets(buf, sizeof(buf), stdin))
            continue;

        trim_newline(buf);

        if (!is_blank(buf)) {
            strncpy(st->name, buf, sizeof(st->name) - 1);
            st->name[sizeof(st->name) - 1] = '\0';
            break;
        }

        printf("%s\n\n", tr(st, "LOGIN_ERR_EMPTY"));
    }

    // -------- Numero / ID --------
    while (1) {
        printf("%s", tr(st, "LOGIN_ID")); 
        if (!fgets(buf, sizeof(buf), stdin))
            continue;

        trim_newline(buf);

        if (!is_blank(buf)) {
            strncpy(st->number, buf, sizeof(st->number) - 1);
            st->number[sizeof(st->number) - 1] = '\0';
            break;
        }

        printf("%s\n\n", tr(st, "LOGIN_ERR_EMPTY"));
    }

    st->logged_in = true;



    // Guardar último utilizador
    FILE *f = fopen(DATA_DIR "/last_user.txt", "w");
    if (f) {
        fprintf(f, "%s\n%s\n", st->name, st->number);
        fclose(f);
    }

    // Guardar numa lista (users.csv)
    FILE *csv = fopen(DATA_DIR "/users.csv", "a");
    if (csv) {
        fprintf(csv, "\"%s\",\"%s\"\n", st->name, st->number);
        fclose(csv);
        }
    }

