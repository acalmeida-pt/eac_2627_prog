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
| * Ficheiro:     pdf.c                                                       |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Geração de relatórios em PDF (LibHaru), incluindo           |
|                 paginação, rodapé e inclusão de gráficos.                   |
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#include "pdf.h"
#include "lang.h"
#include "constants.h"
#include "utils.h"

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#include <hpdf.h>

// ---------------- helpers ----------------

static void now_string(char *out, int max) {
    time_t t = time(NULL);
    struct tm *tmv = localtime(&t);
    strftime(out, max, "%Y-%m-%d %H:%M:%S", tmv);
}

static void sanitize_filename(char *s) {
    for (int i = 0; s[i]; i++) {
        char c = s[i];
        if (c == '\\' || c == '/' || c == ':' || c == '*' || c == '?' ||
            c == '"'  || c == '<' || c == '>' || c == '|') {
            s[i] = '_';
        }
    }
}

static void error_handler(HPDF_STATUS error_no, HPDF_STATUS detail_no, void *user_data) {
    (void)error_no;
    (void)detail_no;
    int *flag = (int*)user_data;
    *flag = 1;
}

static void ascii_sanitize(char *s) {
    for (int i = 0; s[i]; i++) {
        unsigned char uc = (unsigned char)s[i];
        if (uc < 32 || uc > 126) s[i] = '?';
    }
}

static void trim_spaces(char *s) {
    if (!s) return;

    int start = 0;
    while (s[start] && isspace((unsigned char)s[start])) start++;
    if (start > 0) memmove(s, s + start, strlen(s + start) + 1);

    int n = (int)strlen(s);
    while (n > 0 && isspace((unsigned char)s[n - 1])) {
        s[n - 1] = '\0';
        n--;
    }
}

static void pdf_force_black(HPDF_Page page) {
    // Ajuda a evitar “mudança de cor” entre elementos
    HPDF_Page_SetRGBFill(page, 0.0f, 0.0f, 0.0f);
    HPDF_Page_SetRGBStroke(page, 0.0f, 0.0f, 0.0f);
}

// ---------------- seletores PT/EN ----------------

static const char* report_text_for_lang(const AppState *st) {
    return (st->lang == LANG_PT) ? st->report_pt : st->report_en;
}

static const char* signal_text_for_lang(const AppState *st, int idx) {
    return (st->lang == LANG_PT) ? st->signal_text_pt[idx] : st->signal_text_en[idx];
}

static const char* cc_summary_for_lang(const AppState *st, int idx) {
    return (st->lang == LANG_PT) ? st->cc_draw_text_pt[idx] : st->cc_draw_text_en[idx];
}

// Conta apenas paginas de sinais que realmente existam
static int count_signal_pages(const AppState *st) {
    int c = 0;
    for (int i = 0; i < st->signal_count; i++) {
        if (st->signal_text_pt[i][0] || st->signal_text_en[i][0] || st->signal_png[i][0]) c++;
    }
    return c;
}

// Codigo de cores: 1 pagina se existir pelo menos 1 conversao
static int count_colorcode_pages(const AppState *st) {
    return (st->cc_draw_count > 0) ? 1 : 0;
}

// ---------------- rodape ----------------

static void footer_text_build(char *out, size_t out_sz,
                              const AppState *st, const char *date,
                              int page_no, int total_pages) {
    char name[120], id[80], dt[80];

    snprintf(name, sizeof(name), "%s", st->name);
    snprintf(id,   sizeof(id),   "%s", st->number);
    snprintf(dt,   sizeof(dt),   "%s", date);

    ascii_sanitize(name);
    ascii_sanitize(id);
    ascii_sanitize(dt);

    // Rodape traduzido via lang.c
    snprintf(out, out_sz,
             "%s: %s | %s: %s | %s: %s | %s %d/%d",
             tr(st, "PDF_FOOT_NAME"), name,
             tr(st, "PDF_FOOT_ID"),   id,
             tr(st, "PDF_FOOT_DATE"), dt,
             tr(st, "PDF_FOOT_PAGE"), page_no, total_pages);

    ascii_sanitize(out);
}

static void pdf_draw_footer(HPDF_Page page, HPDF_Font font,
                            const AppState *st, const char *date,
                            int page_no, int total_pages) {
    float pw = HPDF_Page_GetWidth(page);

    float y_line = 45.0f;
    float y_text = 30.0f;

    pdf_force_black(page);

    // linha separadora
    HPDF_Page_SetLineWidth(page, 0.5f);
    HPDF_Page_MoveTo(page, 50.0f, y_line);
    HPDF_Page_LineTo(page, pw - 50.0f, y_line);
    HPDF_Page_Stroke(page);

    char foot[256];
    footer_text_build(foot, sizeof(foot), st, date, page_no, total_pages);

    HPDF_Page_BeginText(page);
    HPDF_Page_SetFontAndSize(page, font, 9);

    float tw = HPDF_Page_TextWidth(page, foot);
    float x = (pw - tw) / 2.0f;
    if (x < 50.0f) x = 50.0f;

    HPDF_Page_TextOut(page, x, y_text, foot);
    HPDF_Page_EndText(page);
}

// ---------------- pedir nome do ficheiro ----------------

static void ask_pdf_filename(const AppState *st, char *out_base, size_t out_sz) {
    char buf[128];

    char def_id[64];
    snprintf(def_id, sizeof(def_id), "%s", (st->number[0] ? st->number : "user"));
    sanitize_filename(def_id);

    char def_base[128];
    snprintf(def_base, sizeof(def_base), "report_%s", def_id);

    printf("%s", tr(st, "PDF_ASK_NAME"));

    buf[0] = '\0';
    if (!read_line(buf, sizeof(buf))) {
        snprintf(out_base, out_sz, "%s", def_base);
        return;
    }

    trim_spaces(buf);

    if (buf[0] == '\0') {
        snprintf(out_base, out_sz, "%s", def_base);
    } else {
        sanitize_filename(buf);
        snprintf(out_base, out_sz, "%s", buf);
    }

    ascii_sanitize(out_base);
}

// ---------------- texto multi-linha ----------------

// Imprime texto multi-linha (uma linha por '\n') e devolve o novo Y
static float pdf_text_block(HPDF_Page page, HPDF_Font font, float x, float y, const char *text, float font_size) {
    pdf_force_black(page);

    HPDF_Page_BeginText(page);
    HPDF_Page_SetFontAndSize(page, font, font_size);

    const char *p = text;
    char line[256];

    float step = font_size + 2.0f;

    while (p && *p) {
        int k = 0;
        while (*p && *p != '\n' && k < (int)sizeof(line) - 1) {
            unsigned char uc = (unsigned char)*p++;
            line[k++] = (uc < 32 || uc > 126) ? '?' : (char)uc;
        }
        line[k] = '\0';
        if (*p == '\n') p++;

        if (line[0] == '\0') {
            y -= step;
            continue;
        }

        HPDF_Page_TextOut(page, x, y, line);
        y -= step;
    }

    HPDF_Page_EndText(page);
    return y;
}

// ---------------- filtro do report para nao duplicar ----------------

static int is_section_header_to_skip(const AppState *st, const char *line) {
    // Se tiver paginas proprias, nao repetimos na pagina 1
    if (strcmp(line, tr(st, "REP_SECTION_SIGNAL")) == 0) return 1;
    if (strcmp(line, tr(st, "REP_SECTION_COLORCODE")) == 0) return 1;
    return 0;
}

// Imprime report mas ignora blocos de secções que são repetidas
static float pdf_print_report_filtered(HPDF_Page page, HPDF_Font font, float x, float y,
                                       const AppState *st, float min_y) {
    pdf_force_black(page);

    HPDF_Page_BeginText(page);
    HPDF_Page_SetFontAndSize(page, font, 12);

    // Escolhe o report conforme a lingua do PDF (st.lang)
    const char *p = report_text_for_lang(st);

    char linebuf[256];

    int skipping_block = 0;

    while (p && *p) {
        int k = 0;
        while (*p && *p != '\n' && k < (int)sizeof(linebuf) - 1) {
            unsigned char uc = (unsigned char)*p++;
            linebuf[k++] = (uc < 32 || uc > 126) ? '?' : (char)uc;
        }
        linebuf[k] = '\0';
        if (*p == '\n') p++;

        // Se nao houver espaço, paramos
        if (y < min_y) break;

        // separador 
        if (strcmp(linebuf, "--------------------------------") == 0) {
            skipping_block = 0;
            HPDF_Page_TextOut(page, x, y, linebuf);
            y -= 14;
            continue;
        }

        
        if (!skipping_block && is_section_header_to_skip(st, linebuf)) {
            skipping_block = 1;
            continue;
        }

        if (skipping_block) {
            // Fim do bloco quando aparece linha vazia
            if (linebuf[0] == '\0') skipping_block = 0;
            continue;
        }

        // Imprimir linha normal
        HPDF_Page_TextOut(page, x, y, linebuf);
        y -= 14;
    }

    HPDF_Page_EndText(page);
    return y;
}

// ---------------- resistor drawing (codigo de cores) ----------------

static void cc_index_to_rgb(int idx, float *r, float *g, float *b) {
    *r = 0.5f; *g = 0.5f; *b = 0.5f;
    switch (idx) {
        case 0:  *r=0.0f;  *g=0.0f;  *b=0.0f;  break;
        case 1:  *r=0.40f; *g=0.26f; *b=0.13f; break;
        case 2:  *r=0.85f; *g=0.0f;  *b=0.0f;  break;
        case 3:  *r=1.0f;  *g=0.55f; *b=0.0f;  break;
        case 4:  *r=1.0f;  *g=0.95f; *b=0.0f;  break;
        case 5:  *r=0.0f;  *g=0.60f; *b=0.0f;  break;
        case 6:  *r=0.0f;  *g=0.35f; *b=0.85f; break;
        case 7:  *r=0.55f; *g=0.0f;  *b=0.55f; break;
        case 8:  *r=0.50f; *g=0.50f; *b=0.50f; break;
        case 9:  *r=1.0f;  *g=1.0f;  *b=1.0f;  break;
        case 10: *r=0.83f; *g=0.68f; *b=0.21f; break;
        case 11: *r=0.75f; *g=0.75f; *b=0.75f; break;
        default: break;
    }
}

static void pdf_draw_band_rounded(HPDF_Page page, float bx, float by, float bw, float bh,
                                 float r, float g, float b) {
    float br = 3.0f;

    HPDF_Page_SetRGBFill(page, r, g, b);
    HPDF_Page_Rectangle(page, bx + br, by, bw - 2*br, bh);
    HPDF_Page_Fill(page);

    HPDF_Page_Circle(page, bx + br,      by + br,      br); HPDF_Page_Fill(page);
    HPDF_Page_Circle(page, bx + bw-br,   by + br,      br); HPDF_Page_Fill(page);
    HPDF_Page_Circle(page, bx + br,      by + bh-br,   br); HPDF_Page_Fill(page);
    HPDF_Page_Circle(page, bx + bw-br,   by + bh-br,   br); HPDF_Page_Fill(page);

    HPDF_Page_SetRGBStroke(page, 0.15f, 0.15f, 0.15f);
    HPDF_Page_SetLineWidth(page, 0.5f);
    HPDF_Page_Rectangle(page, bx + br, by, bw - 2*br, bh);
    HPDF_Page_Stroke(page);
}

static float pdf_draw_resistor_one(HPDF_Page page, float x_center, float y_top,
                                  int band_count, const int idx5[5]) {
    float body_w = 360.0f;
    float body_h = 40.0f;
    float radius = body_h / 2.0f;

    float body_x = x_center - body_w / 2.0f;
    float body_y = y_top - body_h;

    if (body_y < 110.0f) return y_top;

    float cy = body_y + radius;

    // terminais
    HPDF_Page_SetLineWidth(page, 1.1f);
    HPDF_Page_SetRGBStroke(page, 0.25f, 0.25f, 0.25f);
    HPDF_Page_MoveTo(page, body_x - 60.0f, cy);
    HPDF_Page_LineTo(page, body_x, cy);
    HPDF_Page_Stroke(page);

    HPDF_Page_MoveTo(page, body_x + body_w, cy);
    HPDF_Page_LineTo(page, body_x + body_w + 60.0f, cy);
    HPDF_Page_Stroke(page);

    // sombra suave
    {
        float sx = body_x + 2.0f;
        float sy = body_y - 2.0f;
        HPDF_Page_SetRGBFill(page, 0.82f, 0.82f, 0.80f);

        HPDF_Page_Rectangle(page, sx + radius, sy, body_w - 2*radius, body_h);
        HPDF_Page_Fill(page);
        HPDF_Page_Circle(page, sx + radius, sy + radius, radius);
        HPDF_Page_Fill(page);
        HPDF_Page_Circle(page, sx + body_w - radius, sy + radius, radius);
        HPDF_Page_Fill(page);
    }

    // corpo principal
    HPDF_Page_SetRGBFill(page, 0.95f, 0.94f, 0.90f);
    HPDF_Page_Rectangle(page, body_x + radius, body_y, body_w - 2*radius, body_h);
    HPDF_Page_Fill(page);
    HPDF_Page_Circle(page, body_x + radius, body_y + radius, radius);
    HPDF_Page_Fill(page);
    HPDF_Page_Circle(page, body_x + body_w - radius, body_y + radius, radius);
    HPDF_Page_Fill(page);

    // highlight
    HPDF_Page_SetRGBFill(page, 0.98f, 0.97f, 0.94f);
    HPDF_Page_Rectangle(page, body_x + radius, body_y + body_h*0.62f, body_w - 2*radius, body_h*0.18f);
    HPDF_Page_Fill(page);

    // contorno
    HPDF_Page_SetLineWidth(page, 0.9f);
    HPDF_Page_SetRGBStroke(page, 0.35f, 0.35f, 0.35f);
    HPDF_Page_Rectangle(page, body_x + radius, body_y, body_w - 2*radius, body_h);
    HPDF_Page_Stroke(page);
    HPDF_Page_Circle(page, body_x + radius, body_y + radius, radius);
    HPDF_Page_Stroke(page);
    HPDF_Page_Circle(page, body_x + body_w - radius, body_y + radius, radius);
    HPDF_Page_Stroke(page);

    // bandas
    int n = band_count;
    int tol_idx = idx5[n - 1];
    int left_count = n - 1;

    float band_y = body_y + 5.0f;
    float band_h = body_h - 10.0f;

    float band_w_left = (n == 5) ? 16.0f : 18.0f;
    float band_w_tol  = 16.0f;

    float inner_left  = body_x + radius + 18.0f;
    float inner_right = body_x + body_w - radius - 18.0f;

    float tol_x = inner_right - band_w_tol - 4.0f;
    float gap_zone = 35.0f;
    float left_area_right = tol_x - gap_zone;

    float left_area_w = left_area_right - inner_left;
    float step = (left_count > 0) ? (left_area_w / (float)(left_count + 1)) : 0.0f;

    for (int i = 0; i < left_count; i++) {
        float r,g,b;
        cc_index_to_rgb(idx5[i], &r, &g, &b);

        float cx = inner_left + (i + 1) * step;
        float bx = cx - band_w_left / 2.0f;

        pdf_draw_band_rounded(page, bx, band_y, band_w_left, band_h, r, g, b);
    }

    {
        float r,g,b;
        cc_index_to_rgb(tol_idx, &r, &g, &b);
        pdf_draw_band_rounded(page, tol_x, band_y, band_w_tol, band_h, r, g, b);
    }

    return body_y - 18.0f;
}

// ---------------- main ----------------

void pdf_generate_report(const AppState *st_in) {
    if (!st_in || !st_in->logged_in) {
        printf("%s\n", tr(st_in, "PDF_NEED_LOGIN"));
        return;
    }

    // Copia local do estado para escolher lingua do PDF sem alterar a app
    AppState st = *st_in;

    int lang_opt = read_int_range(tr(&st, "PDF_LANG_Q"), 1, 2);
    st.lang = (lang_opt == 1) ? LANG_PT : LANG_EN;

    ensure_data_dir_exists();

    char date[64];
    now_string(date, sizeof(date));

    char base[128];
    ask_pdf_filename(&st, base, sizeof(base));

    char filename[260];
    snprintf(filename, sizeof(filename), DATA_DIR "/%s.pdf", base);

    int errflag = 0;
    HPDF_Doc pdf = HPDF_New(error_handler, &errflag);
    if (!pdf || errflag) {
        printf("%s\n", tr(&st, "PDF_FAIL"));
        return;
    }

    HPDF_SetCompressionMode(pdf, HPDF_COMP_ALL);
    HPDF_Font font = HPDF_GetFont(pdf, "Helvetica", NULL);

    int signal_pages   = count_signal_pages(&st);
    int colorcode_page = count_colorcode_pages(&st);
    int total_pages    = 1 + colorcode_page + signal_pages;

    int page_no = 1;

    // ---------------- Pagina 1: relatorio geral ----------------
    {
        HPDF_Page page = HPDF_AddPage(pdf);
        HPDF_Page_SetSize(page, HPDF_PAGE_SIZE_A4, HPDF_PAGE_PORTRAIT);

        float x = 50.0f;
        float y = 800.0f;

        pdf_force_black(page);

        HPDF_Page_BeginText(page);
        HPDF_Page_SetFontAndSize(page, font, 18);
        HPDF_Page_TextOut(page, x, y, tr(&st, "PDF_TITLE"));
        y -= 34;

        HPDF_Page_SetFontAndSize(page, font, 12);
        HPDF_Page_TextOut(page, x, y, tr(&st, "PDF_SESSION_DATA"));
        y -= 18;
        HPDF_Page_EndText(page);

        // report filtrado (sem duplicar sinais e colorcode)
        y = pdf_print_report_filtered(page, font, x, y, &st, 90.0f);

        // notas finais (referencias para paginas seguintes)
        pdf_force_black(page);
        HPDF_Page_BeginText(page);
        HPDF_Page_SetFontAndSize(page, font, 12);

        if (colorcode_page && y > 90) {
            y -= 10;
            HPDF_Page_TextOut(page, x, y, tr(&st, "PDF_NOTE_CC"));
            y -= 14;
        }
        if (signal_pages && y > 90) {
            y -= 2;
            HPDF_Page_TextOut(page, x, y, tr(&st, "PDF_NOTE_SIG"));
        }

        HPDF_Page_EndText(page);

        pdf_draw_footer(page, font, &st, date, page_no, total_pages);
        page_no++;
    }

    // ---------------- Pagina codigo de cores ----------------
    if (colorcode_page) {
        HPDF_Page cc = HPDF_AddPage(pdf);
        HPDF_Page_SetSize(cc, HPDF_PAGE_SIZE_A4, HPDF_PAGE_PORTRAIT);

        float x = 50.0f;
        float y = 800.0f;

        pdf_force_black(cc);

        HPDF_Page_BeginText(cc);
        HPDF_Page_SetFontAndSize(cc, font, 16);
        HPDF_Page_TextOut(cc, x, y, tr(&st, "PDF_CC_TITLE"));
        HPDF_Page_EndText(cc);
        y -= 28;

        for (int i = 0; i < st.cc_draw_count; i++) {
            int bc = st.cc_draw_band_count[i];
            const int *idx5 = st.cc_draw_band_index[i];

            // se nao couber, paramos (para ja 1 pagina)
            if (y < 180) break;

            const char *sum = cc_summary_for_lang(&st, i);
            if (!sum || !sum[0]) sum = " "; // evita linha vazia

            pdf_force_black(cc);
            HPDF_Page_BeginText(cc);
            HPDF_Page_SetFontAndSize(cc, font, 12);
            HPDF_Page_TextOut(cc, x, y, sum);
            HPDF_Page_EndText(cc);
            y -= 14;

            float pw = HPDF_Page_GetWidth(cc);
            float xc = pw / 2.0f;

            y = pdf_draw_resistor_one(cc, xc, y, bc, idx5);
            y -= 10;
        }

        pdf_draw_footer(cc, font, &st, date, page_no, total_pages);
        page_no++;
    }

    // ---------------- Paginas de sinais ----------------
    for (int i = 0; i < st.signal_count; i++) {
        const char *sig_txt = signal_text_for_lang(&st, i);
        if (!(sig_txt[0] || st.signal_text_pt[i][0] || st.signal_text_en[i][0] || st.signal_png[i][0])) continue;

        HPDF_Page sp = HPDF_AddPage(pdf);
        HPDF_Page_SetSize(sp, HPDF_PAGE_SIZE_A4, HPDF_PAGE_PORTRAIT);

        float sx = 50.0f;
        float sy = 800.0f;

        pdf_force_black(sp);

        // titulo
        HPDF_Page_BeginText(sp);
        HPDF_Page_SetFontAndSize(sp, font, 16);

        char title[128];
        snprintf(title, sizeof(title), "%s %d", tr(&st, "PDF_SIG_TITLE"), i + 1);
        ascii_sanitize(title);

        HPDF_Page_TextOut(sp, sx, sy, title);
        HPDF_Page_EndText(sp);
        sy -= 30;

        // texto do sinal
        sy = pdf_text_block(sp, font, sx, sy, sig_txt, 12.0f);

        // grafico logo a seguir (sem “saltos” gigantes)
        float img_w = 500.0f;
        float img_h = 220.0f;
        float img_x = 50.0f;

        float img_y = sy - img_h - 12.0f;
        if (img_y < 70.0f) img_y = 70.0f;

        if (st.signal_png[i][0]) {
            HPDF_Image img = HPDF_LoadPngImageFromFile(pdf, st.signal_png[i]);
            if (img) {
                HPDF_Page_DrawImage(sp, img, img_x, img_y, img_w, img_h);
            } else {
                pdf_force_black(sp);
                HPDF_Page_BeginText(sp);
                HPDF_Page_SetFontAndSize(sp, font, 12);
                HPDF_Page_TextOut(sp, sx, img_y + img_h + 10.0f, tr(&st, "PDF_ERR_PNG"));
                HPDF_Page_EndText(sp);
            }
        } else {
            pdf_force_black(sp);
            HPDF_Page_BeginText(sp);
            HPDF_Page_SetFontAndSize(sp, font, 12);
            HPDF_Page_TextOut(sp, sx, img_y + img_h + 10.0f, tr(&st, "PDF_NO_PNG"));
            HPDF_Page_EndText(sp);
        }

        pdf_draw_footer(sp, font, &st, date, page_no, total_pages);
        page_no++;
    }

    HPDF_SaveToFile(pdf, filename);
    HPDF_Free(pdf);

    printf("%s%s\n", tr(&st, "PDF_OK"), filename);
}
