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
| * Ficheiro:     signal_plot.c                                               |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Geração de gráficos de sinais em PNG usando gnuplot.        | 
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#include "signal_plot.h"
#include "constants.h"
#include "utils.h"
#include "app_state.h"

#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static double wave(double t, double A, double f, int type) {
    double w = 2.0 * M_PI * f * t;

    if (type == 1) return A * sin(w);               // seno
    if (type == 2) return (sin(w) >= 0.0) ? A : -A; // quadrada

    double T = 1.0 / f;
    double x = fmod(t, T) / T;
    double y = (x < 0.5) ? (4*x - 1) : (-4*x + 3);
    return A * y;
}

int signal_plot_to_png(AppState *st, int type, double A, double f) {
    ensure_data_dir_exists();

    if (!st) return 0;
    if (st->signal_count >= MAX_SIGNALS) return 0;

    if (f <= 0.0) f = 1.0;
    if (A <= 0.0) A = 1.0;

    int idx = st->signal_count + 1;

    char csv_path[260];
    char gp_path[260];
    char png_path[260];

    snprintf(csv_path, sizeof(csv_path), DATA_DIR "/signal_%03d.csv", idx);
    snprintf(gp_path,  sizeof(gp_path),  DATA_DIR "/signal_%03d.gnu", idx);
    snprintf(png_path, sizeof(png_path), DATA_DIR "/signal_%03d.png", idx);

    FILE *csv = fopen(csv_path, "w");
    if (!csv) return 0;

    double T = 1.0 / f;
    const int N = 1600;
    double span = 2.0 * T;

    for (int i = 0; i < N; i++) {
        double t = (span * i) / (double)(N - 1);
        double y = wave(t, A, f, type);
        fprintf(csv, "%.12g,%.12g\n", t, y);
    }
    fclose(csv);

    FILE *gp = fopen(gp_path, "w");
    if (!gp) return 0;

    const char *style = (type == 2) ? "steps" : "lines";

    fprintf(gp,
        "set terminal pngcairo size 1400,420\n"
        "set output '%s'\n"
        "set datafile separator ','\n"
        "set grid\n"
        "set xlabel 't (s)'\n"
        "set ylabel 'V'\n"
        "set key left top\n"
        "set yrange [%g:%g]\n"
        "set title 'Signal'\n"
        "plot '%s' using 1:2 with %s title 'v(t)'\n",
        png_path,
        -1.2 * A, 1.2 * A,
        csv_path,
        style
    );

    fclose(gp);

    char cmd[700];
    snprintf(cmd, sizeof(cmd), "gnuplot \"%s\"", gp_path);

    int rc = system(cmd);
    if (rc != 0) {
        return 0;
    }

    snprintf(st->signal_png[st->signal_count], PATH_MAX_LEN, "%s", png_path);
    return 1;
}