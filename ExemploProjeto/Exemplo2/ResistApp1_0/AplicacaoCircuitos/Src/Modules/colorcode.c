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
| * Ficheiro:     colorcode.c                                                 |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Faz conversoes das cores das resistencias                   |
|                 Guarda historico de resistencias no AppState                | 
|                 Guarda um resumo por conversao                              |
|                 Gera texto no report para registo da sessao                 |
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#include "colorcode.h"
#include "utils.h"
#include "lang.h"
#include "report.h"
#include "app_state.h"

#include <stdio.h>
#include <math.h>
#include <string.h>

typedef struct {
    const char *name_pt;
    const char *name_en;
    int digit;           // -1 se nao for cor de digito
    double mult_value;   // multiplicador
    int has_mult;
    double tol;          // tolerancia (0.05 = 5%)
    int has_tol;
} Band;

static const Band bands[] = {
    {"Preto","Black",0, 1.0,1, -1,0},
    {"Castanho","Brown",1, 10.0,1, 0.01,1},
    {"Vermelho","Red",2, 100.0,1, 0.02,1},
    {"Laranja","Orange",3, 1000.0,1, -1,0},
    {"Amarelo","Yellow",4, 10000.0,1, -1,0},
    {"Verde","Green",5, 100000.0,1, 0.005,1},
    {"Azul","Blue",6, 1000000.0,1, 0.0025,1},
    {"Violeta","Violet",7, 10000000.0,1, 0.001,1},
    {"Cinzento","Gray",8, 100000000.0,1, 0.0005,1},
    {"Branco","White",9, 1000000000.0,1, -1,0},
    {"Dourado","Gold",-1, 0.1,1, 0.05,1},
    {"Prateado","Silver",-1, 0.01,1, 0.10,1},
};

static int bands_count(void){ return (int)(sizeof(bands)/sizeof(bands[0])); }

// ------------------------- helpers UI -------------------------

static void cc_print_digit_menu(const AppState *st){
    printf("\n%s\n", tr(st, "CC_MENU_DIGITS"));
    for (int i=0;i<10;i++){
        const char *nm = (st->lang==LANG_PT)?bands[i].name_pt:bands[i].name_en;
        printf("%d) %s\n", i, nm);
    }
}

static void cc_print_multiplier_menu(const AppState *st){
    printf("\n%s\n", tr(st, "CC_MENU_MULT"));
    for (int i=0;i<bands_count();i++){
        if (!bands[i].has_mult) continue;
        const char *nm = (st->lang==LANG_PT)?bands[i].name_pt:bands[i].name_en;
        printf("%d) %s (x%.12g)\n", i, nm, bands[i].mult_value);
    }
}

static void cc_print_tolerance_menu(const AppState *st){
    printf("\n%s\n", tr(st, "CC_MENU_TOL"));
    for (int i=0;i<bands_count();i++){
        if (!bands[i].has_tol) continue;
        const char *nm = (st->lang==LANG_PT)?bands[i].name_pt:bands[i].name_en;
        printf("%d) %s (+/- %.3g%%)\n", i, nm, bands[i].tol*100.0);
    }
}

// ------------------------- guardar desenho (historico) -------------------------

static int clamp_color_index(int idx) {
    
    if (idx < 0 || idx > 11) return 8;
    return idx;
}

static const char* tr_lang_local(const AppState *st, Language lang, const char *key) {
    AppState tmp = *st;
    tmp.lang = lang;
    return tr(&tmp, key);
}

static const char* band_name_lang(const AppState *st, int band_idx, Language lang) {
    if (band_idx < 0) return tr_lang_local(st, lang, "GEN_NA");
    return (lang == LANG_PT) ? bands[band_idx].name_pt : bands[band_idx].name_en;
}

static void cc_store_drawing(AppState *st, int band_count, const int idx5_in[5],
                             const char *summary_pt, const char *summary_en) {
    if (!st) return;
    if (band_count != 4 && band_count != 5) return;

    // Se chegou ao limite, "desliza" e remove o mais antigo
    if (st->cc_draw_count >= MAX_CC_DRAWINGS) {
        // memmove é seguro para memória sobreposta
        memmove(&st->cc_draw_band_count[0],
                &st->cc_draw_band_count[1],
                sizeof(st->cc_draw_band_count[0]) * (MAX_CC_DRAWINGS - 1));

        memmove(&st->cc_draw_band_index[0][0],
                &st->cc_draw_band_index[1][0],
                sizeof(st->cc_draw_band_index[0][0]) * (MAX_CC_DRAWINGS - 1) * 5);

        memmove(&st->cc_draw_text_pt[0][0],
                &st->cc_draw_text_pt[1][0],
                sizeof(st->cc_draw_text_pt[0][0]) * (MAX_CC_DRAWINGS - 1) * CC_TEXT_MAX);

        memmove(&st->cc_draw_text_en[0][0],
                &st->cc_draw_text_en[1][0],
                sizeof(st->cc_draw_text_en[0][0]) * (MAX_CC_DRAWINGS - 1) * CC_TEXT_MAX);

        st->cc_draw_count = MAX_CC_DRAWINGS - 1;
    }

    int pos = st->cc_draw_count;

    st->cc_draw_band_count[pos] = band_count;
    for (int k = 0; k < 5; k++) {
        st->cc_draw_band_index[pos][k] = clamp_color_index(idx5_in[k]);
    }

    if (summary_pt && summary_pt[0]) {
        snprintf(st->cc_draw_text_pt[pos], CC_TEXT_MAX, "%s", summary_pt);
    } else {
        st->cc_draw_text_pt[pos][0] = '\0';
    }

    if (summary_en && summary_en[0]) {
        snprintf(st->cc_draw_text_en[pos], CC_TEXT_MAX, "%s", summary_en);
    } else {
        st->cc_draw_text_en[pos][0] = '\0';
    }

    st->cc_draw_count++;

    // compatibilidade (guarda "ultimo")
    st->cc_has_drawing = 1;
    st->cc_band_count  = band_count;
    for (int k = 0; k < 5; k++) st->cc_band_index[k] = st->cc_draw_band_index[pos][k];
}


// ------------------------- report helpers -------------------------

static void report_color_header(AppState *st, const char *bands_key){
    report_add_line(st, "--------------------------------");
    report_add_key(st, "REP_SECTION_COLORCODE");
    report_add_key(st, bands_key);
}

static void report_kv_num(AppState *st, const char *key, double v){
    char pt[256], en[256];
    snprintf(pt, sizeof(pt), "%s: %.6g", tr_lang_local(st, LANG_PT, key), v);
    snprintf(en, sizeof(en), "%s: %.6g", tr_lang_local(st, LANG_EN, key), v);
    report_add_line2(st, pt, en);
}

static void report_kv_text2(AppState *st, const char *key, const char *text_pt, const char *text_en){
    char pt[256], en[256];
    snprintf(pt, sizeof(pt), "%s: %s", tr_lang_local(st, LANG_PT, key), text_pt ? text_pt : "");
    snprintf(en, sizeof(en), "%s: %s", tr_lang_local(st, LANG_EN, key), text_en ? text_en : "");
    report_add_line2(st, pt, en);
}

// ------------------------- conversions -------------------------

static void value_to_bands_4(AppState *st){
    double R = read_double_range(tr(st, "CC_ASK_VALUE_OHM"), 0.0001, 1e12);
    double tol = read_double_range(tr(st, "CC_ASK_TOL_PCT_5"), 0.01, 20.0) / 100.0;

    int exp = 0;
    double x = R;
    while (x >= 100.0) { x /= 10.0; exp++; }
    while (x < 10.0)   { x *= 10.0; exp--; }

    int sig = (int)llround(x);
    if (sig < 10) sig = 10;
    if (sig > 99) sig = 99;

    int d1 = sig / 10;
    int d2 = sig % 10;

    int mult_index = -1;
    double mult_target = pow(10.0, exp);
    for (int i=0;i<bands_count();i++){
        if (bands[i].has_mult && fabs(bands[i].mult_value - mult_target) < 1e-12){
            mult_index = i; break;
        }
    }

    int tol_index = -1;
    double best = 1e9;
    for (int i=0;i<bands_count();i++){
        if (!bands[i].has_tol) continue;
        double diff = fabs(bands[i].tol - tol);
        if (diff < best){ best = diff; tol_index = i; }
    }

    // Nomes para a UI (idioma atual)
    const char *n1 = (st->lang==LANG_PT)?bands[d1].name_pt:bands[d1].name_en;
    const char *n2 = (st->lang==LANG_PT)?bands[d2].name_pt:bands[d2].name_en;
    const char *nm = (mult_index>=0)?((st->lang==LANG_PT)?bands[mult_index].name_pt:bands[mult_index].name_en):tr(st,"GEN_NA");
    const char *nt = (tol_index>=0)?((st->lang==LANG_PT)?bands[tol_index].name_pt:bands[tol_index].name_en):tr(st,"GEN_NA");

    // Nomes para o report/PDF (PT e EN em paralelo)
    const char *n1_pt = band_name_lang(st, d1, LANG_PT);
    const char *n1_en = band_name_lang(st, d1, LANG_EN);
    const char *n2_pt = band_name_lang(st, d2, LANG_PT);
    const char *n2_en = band_name_lang(st, d2, LANG_EN);
    const char *nm_pt = band_name_lang(st, mult_index, LANG_PT);
    const char *nm_en = band_name_lang(st, mult_index, LANG_EN);
    const char *nt_pt = band_name_lang(st, tol_index, LANG_PT);
    const char *nt_en = band_name_lang(st, tol_index, LANG_EN);

    printf("\n%s\n", tr(st, "CC_RES_4_TITLE"));
    printf("%s=%s  %s=%s  %s=%s  %s=%s\n",
           tr(st,"CC_BAND1"), n1,
           tr(st,"CC_BAND2"), n2,
           tr(st,"CC_MULT"),  nm,
           tr(st,"CC_TOL"),   nt);

    // Report (historico)
    report_color_header(st, "REP_BANDS_4");
    report_kv_num(st, "REP_VALUE_OHM", R);
    report_kv_num(st, "REP_TOL_PCT", tol*100.0);
    report_kv_text2(st, "REP_BAND1", n1_pt, n1_en);
    report_kv_text2(st, "REP_BAND2", n2_pt, n2_en);
    report_kv_text2(st, "REP_MULT",  nm_pt, nm_en);
    report_kv_text2(st, "REP_TOL",   nt_pt, nt_en);
    report_add_line(st, "");

    // Texto “profissional” para o PDF (uma linha)
    char summary_pt[CC_TEXT_MAX];
    char summary_en[CC_TEXT_MAX];
    snprintf(summary_pt, sizeof(summary_pt),
             "R=%.6g ohm | Tol=%.3g%% | Bandas: %s, %s, %s, %s",
             R, tol*100.0, n1_pt, n2_pt, nm_pt, nt_pt);
    snprintf(summary_en, sizeof(summary_en),
             "R=%.6g ohm | Tol=%.3g%% | Bands: %s, %s, %s, %s",
             R, tol*100.0, n1_en, n2_en, nm_en, nt_en);

    // Guardar desenho (para o PDF)
    int idx5[5] = { d1, d2, mult_index, tol_index, 8 };
    cc_store_drawing(st, 4, idx5, summary_pt, summary_en);
}

static void value_to_bands_5(AppState *st){
    double R = read_double_range(tr(st, "CC_ASK_VALUE_OHM"), 0.0001, 1e12);
    double tol = read_double_range(tr(st, "CC_ASK_TOL_PCT_1"), 0.01, 20.0) / 100.0;

    int exp = 0;
    double x = R;
    while (x >= 1000.0) { x /= 10.0; exp++; }
    while (x < 100.0)   { x *= 10.0; exp--; }

    int sig = (int)llround(x);
    if (sig < 100) sig = 100;
    if (sig > 999) sig = 999;

    int d1 = sig / 100;
    int d2 = (sig / 10) % 10;
    int d3 = sig % 10;

    int mult_index = -1;
    double mult_target = pow(10.0, exp);
    for (int i=0;i<bands_count();i++){
        if (bands[i].has_mult && fabs(bands[i].mult_value - mult_target) < 1e-12){
            mult_index = i; break;
        }
    }

    int tol_index = -1;
    double best = 1e9;
    for (int i=0;i<bands_count();i++){
        if (!bands[i].has_tol) continue;
        double diff = fabs(bands[i].tol - tol);
        if (diff < best){ best = diff; tol_index = i; }
    }

    // Nomes para a UI (idioma atual)
    const char *n1 = (st->lang==LANG_PT)?bands[d1].name_pt:bands[d1].name_en;
    const char *n2 = (st->lang==LANG_PT)?bands[d2].name_pt:bands[d2].name_en;
    const char *n3 = (st->lang==LANG_PT)?bands[d3].name_pt:bands[d3].name_en;
    const char *nm = (mult_index>=0)?((st->lang==LANG_PT)?bands[mult_index].name_pt:bands[mult_index].name_en):tr(st,"GEN_NA");
    const char *nt = (tol_index>=0)?((st->lang==LANG_PT)?bands[tol_index].name_pt:bands[tol_index].name_en):tr(st,"GEN_NA");

    // Nomes para o report/PDF (PT e EN em paralelo)
    const char *n1_pt = band_name_lang(st, d1, LANG_PT);
    const char *n1_en = band_name_lang(st, d1, LANG_EN);
    const char *n2_pt = band_name_lang(st, d2, LANG_PT);
    const char *n2_en = band_name_lang(st, d2, LANG_EN);
    const char *n3_pt = band_name_lang(st, d3, LANG_PT);
    const char *n3_en = band_name_lang(st, d3, LANG_EN);
    const char *nm_pt = band_name_lang(st, mult_index, LANG_PT);
    const char *nm_en = band_name_lang(st, mult_index, LANG_EN);
    const char *nt_pt = band_name_lang(st, tol_index, LANG_PT);
    const char *nt_en = band_name_lang(st, tol_index, LANG_EN);

    printf("\n%s\n", tr(st, "CC_RES_5_TITLE"));
    printf("%s=%s  %s=%s  %s=%s  %s=%s  %s=%s\n",
           tr(st,"CC_BAND1"), n1,
           tr(st,"CC_BAND2"), n2,
           tr(st,"CC_BAND3"), n3,
           tr(st,"CC_MULT"),  nm,
           tr(st,"CC_TOL"),   nt);

    report_color_header(st, "REP_BANDS_5");
    report_kv_num(st, "REP_VALUE_OHM", R);
    report_kv_num(st, "REP_TOL_PCT", tol*100.0);
    report_kv_text2(st, "REP_BAND1", n1_pt, n1_en);
    report_kv_text2(st, "REP_BAND2", n2_pt, n2_en);
    report_kv_text2(st, "REP_BAND3", n3_pt, n3_en);
    report_kv_text2(st, "REP_MULT",  nm_pt, nm_en);
    report_kv_text2(st, "REP_TOL",   nt_pt, nt_en);
    report_add_line(st, "");

    char summary_pt[CC_TEXT_MAX];
    char summary_en[CC_TEXT_MAX];
    snprintf(summary_pt, sizeof(summary_pt),
             "R=%.6g ohm | Tol=%.3g%% | Bandas: %s, %s, %s, %s, %s",
             R, tol*100.0, n1_pt, n2_pt, n3_pt, nm_pt, nt_pt);
    snprintf(summary_en, sizeof(summary_en),
             "R=%.6g ohm | Tol=%.3g%% | Bands: %s, %s, %s, %s, %s",
             R, tol*100.0, n1_en, n2_en, n3_en, nm_en, nt_en);

    int idx5[5] = { d1, d2, d3, mult_index, tol_index };
    cc_store_drawing(st, 5, idx5, summary_pt, summary_en);
}

static void bands_to_value_4(AppState *st){
    cc_print_digit_menu(st);
    int b1 = read_int_range(tr(st,"CC_ASK_B1_DIG"), 0, 9);
    int b2 = read_int_range(tr(st,"CC_ASK_B2_DIG"), 0, 9);

    cc_print_multiplier_menu(st);
    int bm = read_int_range(tr(st,"CC_ASK_MULT_IDX"), 0, bands_count()-1);
    if (!bands[bm].has_mult) { printf("%s\n", tr(st,"CC_ERR_MULT")); return; }

    cc_print_tolerance_menu(st);
    int bt = read_int_range(tr(st,"CC_ASK_TOL_IDX"), 0, bands_count()-1);
    if (!bands[bt].has_tol) { printf("%s\n", tr(st,"CC_ERR_TOL")); return; }

    double base = b1*10 + b2;
    double R = base * bands[bm].mult_value;

    printf("\n%s %.6g ohm  (+/- %.3g%%)\n", tr(st,"CC_OUT_VALUE"), R, bands[bt].tol*100.0);

    report_color_header(st, "REP_BANDS_4");
    report_kv_text2(st, "REP_BAND1", band_name_lang(st, b1, LANG_PT), band_name_lang(st, b1, LANG_EN));
    report_kv_text2(st, "REP_BAND2", band_name_lang(st, b2, LANG_PT), band_name_lang(st, b2, LANG_EN));
    report_kv_text2(st, "REP_MULT",  band_name_lang(st, bm, LANG_PT), band_name_lang(st, bm, LANG_EN));
    report_kv_text2(st, "REP_TOL",   band_name_lang(st, bt, LANG_PT), band_name_lang(st, bt, LANG_EN));
    report_kv_num(st, "REP_VALUE_OHM", R);
    report_add_line(st, "");

    const char *n1_pt = band_name_lang(st, b1, LANG_PT);
    const char *n1_en = band_name_lang(st, b1, LANG_EN);
    const char *n2_pt = band_name_lang(st, b2, LANG_PT);
    const char *n2_en = band_name_lang(st, b2, LANG_EN);
    const char *nm_pt = band_name_lang(st, bm, LANG_PT);
    const char *nm_en = band_name_lang(st, bm, LANG_EN);
    const char *nt_pt = band_name_lang(st, bt, LANG_PT);
    const char *nt_en = band_name_lang(st, bt, LANG_EN);

    char summary_pt[CC_TEXT_MAX];
    char summary_en[CC_TEXT_MAX];
    snprintf(summary_pt, sizeof(summary_pt),
             "R=%.6g ohm | Tol=%.3g%% | Bandas: %s, %s, %s, %s",
             R, bands[bt].tol*100.0, n1_pt, n2_pt, nm_pt, nt_pt);
    snprintf(summary_en, sizeof(summary_en),
             "R=%.6g ohm | Tol=%.3g%% | Bands: %s, %s, %s, %s",
             R, bands[bt].tol*100.0, n1_en, n2_en, nm_en, nt_en);

    int idx5[5] = { b1, b2, bm, bt, 8 };
    cc_store_drawing(st, 4, idx5, summary_pt, summary_en);
}

static void bands_to_value_5(AppState *st){
    cc_print_digit_menu(st);
    int b1 = read_int_range(tr(st,"CC_ASK_B1_DIG"), 0, 9);
    int b2 = read_int_range(tr(st,"CC_ASK_B2_DIG"), 0, 9);
    int b3 = read_int_range(tr(st,"CC_ASK_B3_DIG"), 0, 9);

    cc_print_multiplier_menu(st);
    int bm = read_int_range(tr(st,"CC_ASK_MULT_IDX"), 0, bands_count()-1);
    if (!bands[bm].has_mult) { printf("%s\n", tr(st,"CC_ERR_MULT")); return; }

    cc_print_tolerance_menu(st);
    int bt = read_int_range(tr(st,"CC_ASK_TOL_IDX"), 0, bands_count()-1);
    if (!bands[bt].has_tol) { printf("%s\n", tr(st,"CC_ERR_TOL")); return; }

    double base = b1*100 + b2*10 + b3;
    double R = base * bands[bm].mult_value;

    printf("\n%s %.6g ohm  (+/- %.3g%%)\n", tr(st,"CC_OUT_VALUE"), R, bands[bt].tol*100.0);

    report_color_header(st, "REP_BANDS_5");
    report_kv_text2(st, "REP_BAND1", band_name_lang(st, b1, LANG_PT), band_name_lang(st, b1, LANG_EN));
    report_kv_text2(st, "REP_BAND2", band_name_lang(st, b2, LANG_PT), band_name_lang(st, b2, LANG_EN));
    report_kv_text2(st, "REP_BAND3", band_name_lang(st, b3, LANG_PT), band_name_lang(st, b3, LANG_EN));
    report_kv_text2(st, "REP_MULT",  band_name_lang(st, bm, LANG_PT), band_name_lang(st, bm, LANG_EN));
    report_kv_text2(st, "REP_TOL",   band_name_lang(st, bt, LANG_PT), band_name_lang(st, bt, LANG_EN));
    report_kv_num(st, "REP_VALUE_OHM", R);
    report_add_line(st, "");

    const char *n1_pt = band_name_lang(st, b1, LANG_PT);
    const char *n1_en = band_name_lang(st, b1, LANG_EN);
    const char *n2_pt = band_name_lang(st, b2, LANG_PT);
    const char *n2_en = band_name_lang(st, b2, LANG_EN);
    const char *n3_pt = band_name_lang(st, b3, LANG_PT);
    const char *n3_en = band_name_lang(st, b3, LANG_EN);
    const char *nm_pt = band_name_lang(st, bm, LANG_PT);
    const char *nm_en = band_name_lang(st, bm, LANG_EN);
    const char *nt_pt = band_name_lang(st, bt, LANG_PT);
    const char *nt_en = band_name_lang(st, bt, LANG_EN);

    char summary_pt[CC_TEXT_MAX];
    char summary_en[CC_TEXT_MAX];
    snprintf(summary_pt, sizeof(summary_pt),
             "R=%.6g ohm | Tol=%.3g%% | Bandas: %s, %s, %s, %s, %s",
             R, bands[bt].tol*100.0, n1_pt, n2_pt, n3_pt, nm_pt, nt_pt);
    snprintf(summary_en, sizeof(summary_en),
             "R=%.6g ohm | Tol=%.3g%% | Bands: %s, %s, %s, %s, %s",
             R, bands[bt].tol*100.0, n1_en, n2_en, n3_en, nm_en, nt_en);

    int idx5[5] = { b1, b2, b3, bm, bt };
    cc_store_drawing(st, 5, idx5, summary_pt, summary_en);
}

// ------------------------- public menu -------------------------

void colorcode_menu(AppState *st) {
    if (!st) return;

    printf("\n--- %s ---\n", tr(st, "CC_TITLE"));
    printf("1) %s\n", tr(st, "CC_OP_1"));
    printf("2) %s\n", tr(st, "CC_OP_2"));
    printf("3) %s\n", tr(st, "CC_OP_3"));
    printf("4) %s\n", tr(st, "CC_OP_4"));

    int op = read_int_range(tr(st, "GEN_CHOICE"), 1, 4);

    if (op==1) value_to_bands_4(st);
    if (op==2) bands_to_value_4(st);
    if (op==3) value_to_bands_5(st);
    if (op==4) bands_to_value_5(st);
}
