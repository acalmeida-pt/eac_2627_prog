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
| * Ficheiro:     nodal.c                                                     |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Análise nodal (KCL): montagem do sistema linear e           |
|                 cálculo das tensões nodais.                                 | 
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#include "nodal.h"
#include "linalg.h"
#include "utils.h"
#include "lang.h"

#include <stdio.h>
#include <string.h>

/*
    Analise Nodal (KCL):
    - N nos (exclui GND)
    - Resistores entre nos (a, b, R)
    - Fontes de corrente (a -> b, I)
    - Monta matriz de condutancias G e vetor b
*/

typedef struct { int a, b; double R; } Res;
typedef struct { int a, b; double I; } Isrc;

void nodal_menu(AppState *st) {
    if (!st) return;

    printf("\n%s\n", tr(st, "NODAL_TITLE"));

    int N = read_int_range(tr(st, "NODAL_ASK_N"), 1, 32);

    int M = read_int_range(tr(st, "NODAL_ASK_RN"), 0, 64);

    Res rs[64];
    for (int k = 0; k < M; k++) {
        char prompt[128];

        snprintf(prompt, sizeof(prompt), tr(st, "NODAL_R_A"), k+1, N);
        rs[k].a = read_int_range(prompt, 0, N);

        snprintf(prompt, sizeof(prompt), tr(st, "NODAL_R_B"), k+1, N);
        rs[k].b = read_int_range(prompt, 0, N);

        snprintf(prompt, sizeof(prompt), tr(st, "NODAL_R_R"), k+1);
        rs[k].R = read_double_range(prompt, 1e-9, 1e12);

        // Nota: R minimo evita divisao por zero e instabilidades
        if (rs[k].R < 1e-9) rs[k].R = 1e-9;
    }

    int K = read_int_range(tr(st, "NODAL_ASK_K"), 0, 64);

    Isrc is[64];
    for (int k = 0; k < K; k++) {
        char prompt[128];

        snprintf(prompt, sizeof(prompt), tr(st, "NODAL_IS_A"), k+1, N);
        is[k].a = read_int_range(prompt, 0, N);

        snprintf(prompt, sizeof(prompt), tr(st, "NODAL_IS_B"), k+1, N);
        is[k].b = read_int_range(prompt, 0, N);

        snprintf(prompt, sizeof(prompt), tr(st, "NODAL_IS_I"), k+1);
        is[k].I = read_double_range(prompt, -1e9, 1e9);
    }

    // Matriz e vetores
    double G[32][32];
    double bvec[32];
    double v[32];
    memset(G, 0, sizeof(G));
    memset(bvec, 0, sizeof(bvec));
    memset(v, 0, sizeof(v));

    // Montar G com resistencias
    for (int k = 0; k < M; k++) {
        int a = rs[k].a;
        int c = rs[k].b;

        // condutancia
        double g = 1.0 / rs[k].R;

        // nos 1..N -> indices 0..N-1
        // no 0 = GND nao entra como variavel
        if (a != 0) G[a-1][a-1] += g;
        if (c != 0) G[c-1][c-1] += g;
        if (a != 0 && c != 0) {
            G[a-1][c-1] -= g;
            G[c-1][a-1] -= g;
        }
    }

    // Montar b com fontes de corrente
    for (int k = 0; k < K; k++) {
        int a = is[k].a;
        int c = is[k].b;
        double I = is[k].I;

        if (a != 0) bvec[a-1] -= I;
        if (c != 0) bvec[c-1] += I;
    }

    // Resolver
    if (!gauss_solve(N, G, bvec, v)) {
        printf("%s\n", tr(st, "NODAL_ERR_SING"));
        return;
    }

    // Mostrar resultados
    printf("\n%s\n", tr(st, "NODAL_RESULT"));
    for (int i = 0; i < N; i++) {
        printf(tr(st, "NODAL_VNODE"), i+1, v[i]);
        putchar('\n');
    }
}