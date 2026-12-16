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
| * Ficheiro:     mesh.c                                                      |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Análise por malhas (KVL): construção e resolução do         |
|                 sistema linear A·I = V via eliminação de Gauss.             | 
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#include "mesh.h"
#include "linalg.h"
#include "utils.h"
#include "lang.h"

#include <stdio.h>
#include <string.h>

/*
    Analise por Malhas (KVL):
    - Utilizador define numero de malhas (M)
    - Preenche a matriz A (MxM) e o vetor V (M)
    - Resolve A * I = V
*/

void mesh_menu(AppState *st) {
    if (!st) return;

    printf("\n%s\n", tr(st, "MESH_TITLE"));

    int M = read_int_range(tr(st, "MESH_ASK_M"), 1, 32);

    double A[32][32];
    double V[32];
    double I[32];
    memset(A, 0, sizeof(A));
    memset(V, 0, sizeof(V));
    memset(I, 0, sizeof(I));

    printf("%s\n", tr(st, "MESH_EXPLAIN_1"));
    printf("%s\n", tr(st, "MESH_EXPLAIN_2"));

    for (int r = 0; r < M; r++) {
        for (int c = 0; c < M; c++) {
            char prompt[64];
            snprintf(prompt, sizeof(prompt), tr(st, "MESH_A_PROMPT"), r+1, c+1);
            A[r][c] = read_double_range(prompt, -1e12, 1e12);
        }

        {
            char prompt[64];
            snprintf(prompt, sizeof(prompt), tr(st, "MESH_V_PROMPT"), r+1);
            V[r] = read_double_range(prompt, -1e12, 1e12);
        }
    }

    if (!gauss_solve(M, A, V, I)) {
        printf("%s\n", tr(st, "MESH_ERR_SING"));
        return;
    }

    printf("\n%s\n", tr(st, "MESH_RESULT"));
    for (int k = 0; k < M; k++) {
        printf(tr(st, "MESH_I"), k+1, I[k]);
        putchar('\n');
    }
}