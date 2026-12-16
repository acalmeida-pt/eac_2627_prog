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
| * Ficheiro:     signal_live.c                                               |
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
#include "signal_live.h"
#include <math.h>
#include <time.h>
#include <ncursesw/curses.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static double wave(double t, double A, double f, int type){
    double w = 2.0 * M_PI * f * t;

    if (type == 1) return A * sin(w);               // sinusoidal
    if (type == 2) return (sin(w) >= 0) ? A : -A;   // quadrado

    // triangulo
    double T = 1.0 / f;
    double x = fmod(t, T) / T; // 0..1
    double y = (x < 0.5) ? (4*x - 1) : (-4*x + 3); 
    return A * y;
}

static const char* type_name(Language lang, int type){
    if (lang == LANG_PT) {
        if (type == 1) return "SINUSOIDAL";
        if (type == 2) return "QUADRADA";
        return "TRIANGULAR";
    } else {
        if (type == 1) return "SINE";
        if (type == 2) return "SQUARE";
        return "TRIANGLE";
    }
}

static void sleep_ns(long ns){
    struct timespec ts;
    ts.tv_sec = 0;
    ts.tv_nsec = ns;
    nanosleep(&ts, NULL);
}

void signal_live_run(Language lang, int type, double A, double f){
    if (A <= 0) A = 1.0;
    if (f <= 0) f = 1.0;

    const double A0 = A;
    const double f0 = f;
    const int type0 = (type>=1 && type<=3) ? type : 1;

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);

    int rows, cols;
    getmaxyx(stdscr, rows, cols);

    int h = rows - 3;     
    int w = cols;         

    const int fps = 40;
    double t0 = 0.0;

    while (1) {
        int ch = getch();

        if (ch == 'q' || ch == 'Q' || ch == 27) break;

       
        if (ch == '+') f *= 1.10;
        if (ch == '-') f /= 1.10;

        if (ch == 'a' || ch == 'A') A *= 1.10;
        if (ch == 'z' || ch == 'Z') A /= 1.10;

        if (ch == '1') type = 1;
        if (ch == '2') type = 2;
        if (ch == '3') type = 3;

        if (ch == 'r' || ch == 'R') { A = A0; f = f0; type = type0; }

        if (A < 1e-6) A = 1e-6;
        if (A > 1e6)  A = 1e6;
        if (f < 1e-3) f = 1e-3;
        if (f > 1e6)  f = 1e6;

        erase();

        
        int mid = h / 2;
        for (int x = 0; x < w; x++) mvaddch(mid, x, '-');

       
        double T = 1.0 / f;
        double span = 2.0 * T;
        double dt = span / (w - 1);

        
        int prev_row = -1;

for (int x = 0; x < w; x++) {
    double tt = t0 + x * dt;
    double yy = wave(tt, A, f, type);

    if (yy > A) yy = A;
    if (yy < -A) yy = -A;

    double norm = (A - yy) / (2.0 * A); // 0..1
    int row = (int)lround(norm * (h - 1));

    if (row < 0) row = 0;
    if (row >= h) row = h - 1;

    mvaddch(row, x, '*');

    // desenhar linha vertical quando ha salto (onda quadrada)
    if (prev_row >= 0 && prev_row != row) {
        int r0 = prev_row, r1 = row;
        if (r0 > r1) { int tmp = r0; r0 = r1; r1 = tmp; }

        for (int r = r0; r <= r1; r++) {
            mvaddch(r, x, '*');
        }
    }

    prev_row = row;
}


        
        if (lang == LANG_PT) {
            mvprintw(h, 0, "LIVE  tipo=%s  A=%.4g  f=%.4gHz  T=%.4gs",
                     type_name(lang, type), A, f, 1.0/f);
            mvprintw(h+1, 0, "teclas: q=sair  +/- freq  a/z amp  1/2/3 tipo  r=reset");
        } else {
            mvprintw(h, 0, "LIVE  type=%s  A=%.4g  f=%.4gHz  T=%.4gs",
                     type_name(lang, type), A, f, 1.0/f);
            mvprintw(h+1, 0, "keys: q=quit  +/- freq  a/z amp  1/2/3 type  r=reset");
        }

        refresh();

        
        t0 += span / fps * 0.35;

        sleep_ns((long)(1e9 / fps));
    }

    endwin();
}
