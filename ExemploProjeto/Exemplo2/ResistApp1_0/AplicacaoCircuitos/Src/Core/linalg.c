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
| * Ficheiro:     linalg.c                                                    |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Utilitários de álgebra linear                               | 
|                 (resolução de sistemas lineares) usados em análise nodal.   |
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#include "linalg.h"
#include <math.h>

/**
 * @brief Resolve um sistema linear A·x=b via eliminação de Gauss com pivotagem parcial.
 *
 * Esta rotina é usada por módulos de análise (ex.: malhas/nodal) para obter tensões ou
 * correntes desconhecidas a partir das equações do circuito. A pivotagem parcial melhora
 * a estabilidade numérica face a matrizes mal condicionadas.
 *
 * @param n Dimensão do sistema (n<=32).
 * @param A Matriz de coeficientes (é modificada in-place durante a eliminação).
 * @param b Vetor termo independente (também modificado in-place).
 * @param x Vetor solução (saída).
 * @return 1 se foi encontrada solução; 0 se o sistema for singular/degenerado.
 */
int gauss_solve(int n, double A[32][32], double b[32], double x[32]) {
    // Eliminação com pivot parcial (mais estável)
    for (int col = 0; col < n; col++) {

        // 1) escolher pivot (linha com maior |A[i][col]|)
        int pivot = col;
        double maxv = fabs(A[col][col]);
        for (int i = col+1; i < n; i++) {
            double v = fabs(A[i][col]);
            if (v > maxv) { maxv = v; pivot = i; }
        }

        // se pivot ~ 0 -> sistema singular
        if (maxv < 1e-12) return 0;

        // 2) trocar linhas se necessário
        if (pivot != col) {
            for (int j = col; j < n; j++) {
                double tmp = A[col][j];
                A[col][j] = A[pivot][j];
                A[pivot][j] = tmp;
            }
            double tb = b[col]; b[col] = b[pivot]; b[pivot] = tb;
        }

        // 3) eliminar abaixo
        for (int i = col+1; i < n; i++) {
            double factor = A[i][col] / A[col][col];
            A[i][col] = 0.0;
            for (int j = col+1; j < n; j++) {
                A[i][j] -= factor * A[col][j];
            }
            b[i] -= factor * b[col];
        }
    }

    // substituição retroativa
    for (int i = n-1; i >= 0; i--) {
        double sum = b[i];
        for (int j = i+1; j < n; j++) sum -= A[i][j] * x[j];
        x[i] = sum / A[i][i];
    }

    return 1;
}
