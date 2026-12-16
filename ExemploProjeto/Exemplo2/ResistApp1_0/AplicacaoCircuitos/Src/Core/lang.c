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
| * Ficheiro:     lang.c                                                      |
| * Autor(es):    Grupo Resistencia.                                          |
| * Data:         2025/2026                                                   |
| * Descrição:    Gestão de traduções (PT/EN) via tabela de chaves            |
|                  para strings.                                              |
| * Disciplina:   Projeto I                                                   |
| * Universidade: IPCA                                                        | 
| * Versão:       1.0                                                         |
| * Linguagem:    C                                                           |
|_____________________________________________________________________________|
*/
#include "lang.h"
#include <string.h>

typedef struct {
    const char *k;
    const char *pt;
    const char *en;
} Entry;

/*
    NOTA IMPORTANTE (regra do projeto):
    - Este ficheiro é "infraestrutura": NUNCA se apagam keys.
    - Só se adicionam keys novas quando aparece texto novo.
    - Se faltar uma key, tr() devolve a key -> aparece no ecrã e fica fácil detetar.
*/

static const Entry E[] = {

    // -------- Gerais / UI --------
    {"WELCOME",        "Bem-vindo! Aplicacao de Analise de Circuitos", "Welcome! Circuit Analysis App"},
    {"LOGIN_TITLE",    "Login / Registo",                               "Login / Register"},
    {"ASK_NAME",       "Nome: ",                                        "Name: "},
    {"ASK_NUMBER",     "Numero (ID): ",                                 "ID number: "},
    {"LANG_CHANGED",   "Idioma alterado.",                              "Language changed."},
    {"INVALID",        "Opcao invalida.",                               "Invalid option."},
    {"BYE",            "Ate a proxima!",                                "Goodbye!"},

    {"GEN_BACK",       "0) Voltar",                                     "0) Back"},
    {"GEN_CONTINUE",   "Prima Enter para continuar...",                 "Press Enter to continue..."},
    {"GEN_CHOICE",     "Opcao: ",                                       "Option: "},
    {"GEN_NA",         "N/A",                                           "N/A"},
    {"UNIT_OHM",       "ohm",                                           "ohm"},

    // -------- Menu Principal --------
    {"MENU_MAIN",
     "Menu Principal:\n"
     "1) Calculadora de Resistencias\n"
     "2) Codigo de Cores (4/5 bandas)\n"
     "3) Analise de Circuitos (Nos / Malhas)\n"
     "4) Thevenin / Norton\n"
     "5) Gerador de Sinais\n"
     "6) Dimensionamento (Disjuntor / Cabo)\n"
     "7) Pesquisa (Mouser)\n"
     "8) Gerar Relatorio PDF\n"
     "9) Alternar Idioma\n"
     "0) Sair\n"
     "Opcao: ",
     "Main Menu:\n"
     "1) Resistor Calculator\n"
     "2) Resistor Color Code (4/5 bands)\n"
     "3) Circuit Analysis (Nodal / Mesh)\n"
     "4) Thevenin / Norton\n"
     "5) Signal Generator\n"
     "6) Sizing (Breaker / Cable)\n"
     "7) Search (Mouser)\n"
     "8) Generate PDF report\n"
     "9) Toggle Language\n"
     "0) Exit\n"
     "Option: "},

    // -------- Submenu Analise --------
    {"SUBMENU_ANALYSIS",
     "Analise de Circuitos:\n"
     "1) Nos (KCL)\n"
     "2) Malhas (KVL)\n"
     "0) Voltar\n"
     "Opcao: ",
     "Circuit Analysis:\n"
     "1) Nodal (KCL)\n"
     "2) Mesh (KVL)\n"
     "0) Back\n"
     "Option: "},

    // -------- PDF --------
    {"PDF_NEED_LOGIN",   "Precisas de fazer login primeiro.",              "You must login first."},
    {"PDF_OK",           "PDF gerado: ",                                   "PDF generated: "},
    {"PDF_FAIL",         "Falha ao gerar PDF.",                            "Failed to generate PDF."},
    {"PDF_ASK_NAME",     "Nome do ficheiro (Enter = automatico): ",        "File name (Enter = automatic): "},
    {"PDF_LANG_Q",       "Linguagem do PDF (1=PT, 2=EN): ",                "PDF language (1=PT, 2=EN): "},
    {"PDF_TITLE",        "Relatorio de Analise de Circuitos",              "Circuit Analysis Report"},
    {"PDF_SESSION_DATA", "Dados da sessao:",                                "Session data:"},
    {"PDF_NOTE_CC",      "Codigo de cores: ver pagina seguinte.",          "Color code: see next page."},
    {"PDF_NOTE_SIG",     "Sinais: ver paginas seguintes.",                  "Signals: see next pages."},
    {"PDF_CC_TITLE",     "Codigo de Cores (Resistencias)",                 "Color Code (Resistors)"},
    {"PDF_SIG_TITLE",    "Sinal",                                          "Signal"},
    {"PDF_ERR_PNG",      "Erro ao carregar imagem PNG.",                   "Failed to load PNG image."},
    {"PDF_NO_PNG",       "Sem imagem PNG para este sinal.",                "No PNG image for this signal."},

    // Rodape traduzido (PDF)
    {"PDF_FOOT_NAME", "Nome",  "Name"},
    {"PDF_FOOT_ID",   "ID",    "ID"},
    {"PDF_FOOT_DATE", "Data",  "Date"},
    {"PDF_FOOT_PAGE", "Pagina","Page"},

    // -------- Report sections (REP_*) --------
    {"REP_SECTION_COLORCODE","Codigo de cores",                 "Color code"},
    {"REP_BANDS_4",          "4 bandas",                        "4-band"},
    {"REP_BANDS_5",          "5 bandas",                        "5-band"},
    {"REP_VALUE_OHM",        "Valor (ohm)",                     "Value (ohm)"},
    {"REP_TOL_PCT",          "Tolerancia (%)",                  "Tolerance (%)"},
    {"REP_BAND1",            "Banda 1",                         "Band 1"},
    {"REP_BAND2",            "Banda 2",                         "Band 2"},
    {"REP_BAND3",            "Banda 3",                         "Band 3"},
    {"REP_MULT",             "Multiplicador",                   "Multiplier"},
    {"REP_TOL",              "Tolerancia",                      "Tolerance"},

    {"REP_SECTION_THENORT",  "Thevenin / Norton",               "Thevenin / Norton"},
    {"REP_VOC",              "Tensao em vazio Voc (V)",         "Open-circuit voltage Voc (V)"},
    {"REP_ISC",              "Corrente de curto Isc (A)",       "Short-circuit current Isc (A)"},
    {"REP_RTH",              "Resistencia Thevenin Rth (ohm)",  "Thevenin resistance Rth (ohm)"},
    {"REP_VTH",              "Tensao Thevenin Vth (V)",         "Thevenin voltage Vth (V)"},
    {"REP_IN",               "Corrente Norton In (A)",          "Norton current In (A)"},
    {"REP_RN",               "Resistencia Norton Rn (ohm)",     "Norton resistance Rn (ohm)"},

    {"REP_SECTION_SIGNAL",   "Gerador de sinal",                "Signal generator"},
    {"REP_SIG_TYPE",         "Tipo de onda",                    "Wave type"},
    {"REP_SIG_SIN",          "Sinusoidal",                      "Sine"},
    {"REP_SIG_SQR",          "Quadrada",                        "Square"},
    {"REP_SIG_TRI",          "Triangular",                      "Triangle"},
    {"REP_AMP",              "Amplitude",                       "Amplitude"},
    {"REP_FREQ",             "Frequencia (Hz)",                 "Frequency (Hz)"},
    {"REP_PER",              "Periodo (s)",                     "Period (s)"},

    {"REP_SECTION_RESISTORS","Calculadora de resistencias",     "Resistor calculator"},
    {"REP_COUNT",            "Quantidade",                      "Count"},
    {"REP_REQ_SERIES",       "Req serie",                       "Req series"},
    {"REP_REQ_PAR",          "Req paralelo",                    "Req parallel"},

    // -------- Nodal (KCL) --------
    {"NODAL_TITLE",      "--- Analise Nodal (Lei dos Nos - KCL) ---", "--- Nodal Analysis (KCL) ---"},
    {"NODAL_ASK_N",      "Numero de nos (sem contar GND) (1..32): ",  "Number of nodes (excluding GND) (1..32): "},
    {"NODAL_ASK_RN",     "Numero de resistores: ",                    "Number of resistors: "},
    {"NODAL_R_A",        "Resistor %d: no a (0=GND..%d): ",           "Resistor %d: node a (0=GND..%d): "},
    {"NODAL_R_B",        "Resistor %d: no b (0=GND..%d): ",           "Resistor %d: node b (0=GND..%d): "},
    {"NODAL_R_R",        "Resistor %d: R (ohm): ",                    "Resistor %d: R (ohm): "},
    {"NODAL_ASK_K",      "Numero de fontes de corrente: ",            "Number of current sources: "},
    {"NODAL_IS_A",       "Fonte %d: de no a (0=GND..%d): ",           "Source %d: from node a (0=GND..%d): "},
    {"NODAL_IS_B",       "Fonte %d: para no b (0=GND..%d): ",         "Source %d: to node b (0=GND..%d): "},
    {"NODAL_IS_I",       "Fonte %d: I (A) (sentido a->b): ",          "Source %d: I (A) (direction a->b): "},
    {"NODAL_ERR_SING",   "Sistema sem solucao estavel (matriz singular). Verifica ligacoes.", "No stable solution (singular matrix). Check connections."},
    {"NODAL_RESULT",     "Tensoes nodais (referencia GND=0V):",        "Node voltages (reference GND=0V):"},
    {"NODAL_VNODE",      "V(no %d) = %.6f V",                         "V(node %d) = %.6f V"},
    {"NODAL_ERR_RANGE",  "Entrada fora do intervalo. Operacao cancelada.", "Input out of range. Operation cancelled."},

    // -------- Mesh (KVL) --------
    {"MESH_TITLE",      "--- Analise por Malhas (Lei das Malhas - KVL) ---", "--- Mesh Analysis (KVL) ---"},
    {"MESH_ASK_M",      "Numero de malhas (1..32): ",                       "Number of meshes (1..32): "},
    {"MESH_EXPLAIN_1",  "Vamos preencher a matriz A (MxM) e o vetor V (M).", "We will fill matrix A (MxM) and vector V (M)."},
    {"MESH_EXPLAIN_2",  "Regra: diagonal = soma resistencias da malha; fora diagonal = -resistencias partilhadas.", "Rule: diagonal = sum of mesh resistances; off-diagonal = -shared resistances."},
    {"MESH_A_PROMPT",   "A[%d][%d]: ",                                      "A[%d][%d]: "},
    {"MESH_V_PROMPT",   "V[%d] (V): ",                                      "V[%d] (V): "},
    {"MESH_ERR_SING",   "Sistema singular. Verifica se as malhas estao bem definidas.", "Singular system. Check mesh definition."},
    {"MESH_RESULT",     "Correntes de malha:",                               "Mesh currents:"},
    {"MESH_I",          "I%d = %.6f A",                                      "I%d = %.6f A"},
    {"MESH_ERR_RANGE",  "Entrada fora do intervalo. Operacao cancelada.",    "Input out of range. Operation cancelled."},

    // -------- Sinais (menu) --------
    {"SIG_MENU_TITLE",  "Gerador de Sinais",     "Signal Generator"},
    {"SIG_CHOICE",      "Opcao: ",               "Option: "},
    {"SIG_SINE",        "Sinusoidal",            "Sine"},
    {"SIG_SQUARE",      "Quadrada",              "Square"},
    {"SIG_TRI",         "Triangular",            "Triangle"},
    {"SIG_BAD_OPT",     "Opcao invalida.",       "Invalid option."},
    {"SIG_LIMIT",       "Atingiu o limite de sinais guardados. Gere o PDF e reinicie a sessao se necessario.",
                        "Signal limit reached. Generate the PDF and restart the session if needed."},
    {"SIG_ASK_A",       "Amplitude (V): ",       "Amplitude (V): "},
    {"SIG_ASK_F",       "Frequencia (Hz): ",     "Frequency (Hz): "},
    {"SIG_T",           "Periodo (s) calculado =", "Computed period (s) ="},
    {"SIG_MODE_TITLE",  "Modo de visualizacao:", "Display mode:"},
    {"SIG_MODE_ASC",    "ASCII (texto)",         "ASCII (text)"},
    {"SIG_MODE_LIVE",   "LIVE (osciloscopio)",   "LIVE (oscilloscope)"},
    {"SIG_ASC_PRE",     "Visualizacao ASCII (1 periodo aproximado):", "ASCII view (approx 1 period):"},
    {"SIG_PNG_FAIL",    "Falha ao gerar grafico PNG.", "Failed to generate PNG plot."},
    {"SIG_PNG_OK",      "Grafico PNG gerado (data/).",  "PNG plot generated (data/)."},

    // -------- Thevenin/Norton --------
    {"TH_ERR_ISC0", "Erro: Isc nao pode ser 0.", "Error: Isc cannot be 0."},
    { "LOGIN_NAME", "Nome: ", "Name: " },
    { "LOGIN_ID", "Numero: ", "ID: " },
    { "LOGIN_ERR_EMPTY",
    "O campo nao pode estar vazio. Tente novamente.",
    "Field cannot be empty. Please try again." },


    // -------- Auth (avisos) --------
    {"AUTH_OK",            "Login efetuado com sucesso.", "Login successful."},
    {"AUTH_ERR_INPUT",     "Erro na leitura do input.",   "Input read error."},
    {"AUTH_ERR_EMPTY",     "Nome/ID nao podem ficar vazios.", "Name/ID cannot be empty."},
    {"AUTH_WARN_LASTUSER", "Aviso: nao foi possivel gravar last_user.txt.", "Warning: could not write last_user.txt."},
    {"AUTH_WARN_USERSCSV", "Aviso: nao foi possivel gravar users.csv.",     "Warning: could not write users.csv."},

    // -------- Resistencias equivalentes (UI) --------
    {"RES_TITLE",      "Resistencias Equivalentes",            "Equivalent Resistors"},
    {"RES_ASK_COUNT",  "Quantas resistencias (1..64)? ",       "How many resistors (1..64)? "},
    {"RES_ASK_RI",     "R%d (ohm): ",                          "R%d (ohm): "},   // <-- esta é a que te faltava
    {"RES_WARN_NEG",   "Aviso: valor negativo convertido para 0.", "Warning: negative value converted to 0."},
    {"RES_OUT_SERIES", "Req serie = ",                         "Req series = "},
    {"RES_OUT_PAR",    "Req paralelo = ",                      "Req parallel = "},

    // -------- Colorcode (menus e prompts) --------
    {"CC_TITLE", "Codigo de Cores", "Color Code"},
    {"CC_OP_1", "Valor -> 4 bandas", "Value -> 4 bands"},
    {"CC_OP_2", "4 bandas -> Valor", "4 bands -> Value"},
    {"CC_OP_3", "Valor -> 5 bandas", "Value -> 5 bands"},
    {"CC_OP_4", "5 bandas -> Valor", "5 bands -> Value"},

    {"CC_MENU_DIGITS", "Digitos (0..9):", "Digits (0..9):"},
    {"CC_MENU_MULT", "Multiplicador:", "Multiplier:"},
    {"CC_MENU_TOL", "Tolerancia:", "Tolerance:"},

    {"CC_ASK_VALUE_OHM", "Valor (ohm): ", "Value (ohm): "},
    {"CC_ASK_TOL_PCT_5", "Tolerancia (percent) ex 5: ", "Tolerance (percent) ex 5: "},
    {"CC_ASK_TOL_PCT_1", "Tolerancia (percent) ex 1: ", "Tolerance (percent) ex 1: "},

    {"CC_RES_4_TITLE", "Resultado 4 bandas:", "4-band result:"},
    {"CC_RES_5_TITLE", "Resultado 5 bandas:", "5-band result:"},

    {"CC_BAND1", "Banda1", "Band1"},
    {"CC_BAND2", "Banda2", "Band2"},
    {"CC_BAND3", "Banda3", "Band3"},
    {"CC_MULT", "Mult", "Mult"},
    {"CC_TOL", "Tol", "Tol"},

    {"CC_ASK_B1_DIG", "Banda1 digito (0..9): ", "Band1 digit (0..9): "},
    {"CC_ASK_B2_DIG", "Banda2 digito (0..9): ", "Band2 digit (0..9): "},
    {"CC_ASK_B3_DIG", "Banda3 digito (0..9): ", "Band3 digit (0..9): "},

    {"CC_ASK_MULT_IDX", "Indice do multiplicador: ", "Multiplier index: "},
    {"CC_ASK_TOL_IDX", "Indice da tolerancia: ", "Tolerance index: "},

    {"CC_ERR_MULT", "Multiplicador invalido.", "Invalid multiplier."},
    {"CC_ERR_TOL", "Tolerancia invalida.", "Invalid tolerance."},

    {"CC_OUT_VALUE", "Valor =", "Value ="},

    // -------- Utils  --------
    {"UTIL_INVALID_NUM", "Numero invalido. Tenta novamente.", "Invalid number. Try again."},
    {"UTIL_OUT_RANGE_I", "Fora do intervalo (%d..%d). Tenta novamente.", "Out of range (%d..%d). Try again."},
    {"UTIL_OUT_RANGE_D", "Fora do intervalo. Tenta novamente.", "Out of range. Try again."},

       // -------- Sizing --------
    {"SZ_TITLE", "Dimensionamento", "Sizing"},
    {"SZ_OP_BREAKER", "Disjuntor", "Breaker"},
    {"SZ_OP_CABLE", "Seccao de Cabos", "Cable section"},

    {"SZ_BREAKER_TITLE", "Disjuntor", "Breaker"},
    {"SZ_ASK_P_W", "Potencia P (W): ", "Power P (W): "},
    {"SZ_ASK_V_V", "Tensao V (V): ", "Voltage V (V): "},
    {"SZ_ERR_BAD_V", "Tensao invalida.", "Invalid voltage."},
    {"SZ_OUT_I_EST", "Corrente estimada = %.3f A", "Estimated current = %.3f A"},
    {"SZ_OUT_BREAKER_SUG", "Sugestao de disjuntor: %d A (aprox.)", "Suggested breaker: %d A (approx.)"},

    {"SZ_CABLE_TITLE", "Seccao de Cabos", "Cable section"},
    {"SZ_ASK_I_A", "Corrente I (A): ", "Current I (A): "},
    {"SZ_ASK_L_M", "Comprimento L (m) (ida): ", "Length L (m) (one-way): "},
    {"SZ_ASK_DROP_PCT", "Queda admissivel (%%) ex: 3: ", "Allowed drop (%%) ex: 3: "},
    {"SZ_ERR_BAD_DATA", "Dados invalidos.", "Invalid data."},
    {"SZ_OUT_S_MIN", "Seccao minima estimada : %.3f mm2", "Estimated minimum section : %.3f mm2"},
    {"SZ_OUT_S_SUG", "Seccao comercial sugerida: %.1f mm2", "Suggested commercial section: %.1f mm2"},

    // Report (sizing) 
    {"SZ_REP_BREAKER_TITLE", "Dimensionamento - Disjuntor", "Sizing - Breaker"},
    {"SZ_REP_CABLE_TITLE",   "Dimensionamento - Seccao de Cabos", "Sizing - Cable section"},

    {"SZ_REP_P", "P = %.6g W", "P = %.6g W"},
    {"SZ_REP_V", "V = %.6g V", "V = %.6g V"},
    {"SZ_REP_I", "I = %.6g A", "I = %.6g A"},
    {"SZ_REP_BREAKER_SUG", "Disjuntor sugerido = %d A", "Suggested breaker = %d A"},

    {"SZ_REP_I_IN", "I = %.6g A", "I = %.6g A"},
    {"SZ_REP_L_IN", "L = %.6g m", "L = %.6g m"},
    {"SZ_REP_V_IN", "V = %.6g V", "V = %.6g V"},
    {"SZ_REP_DROP_IN", "Queda admissivel = %.6g %%", "Allowed drop = %.6g %%"},

    {"SZ_REP_S_MIN", "Seccao minima estimada = %.6g mm2", "Estimated min section = %.6g mm2"},
    {"SZ_REP_S_SUG", "Seccao comercial sugerida = %.6g mm2", "Suggested commercial section = %.6g mm2"},


    // -------- Search --------
    {"SEARCH_TITLE", "Motor de Busca (Mouser)", "Search engine (Mouser)"},
    {"SEARCH_ASK", "Introduz valor/referencia (ex: 2.2k): ", "Enter value/reference (ex: 2.2k): "},
    {"SEARCH_OPENING", "A abrir o browser...", "Opening browser..."},
    {"SEARCH_ERR_INPUT", "Erro ao ler input.", "Input read error."},
    {"SEARCH_ERR_EMPTY", "Pesquisa vazia.", "Empty search."},


    // Report (resistors / thevenin-norton) - formatos bilingues consistentes
    {"REP_COUNT_FMT",       "Quantidade: %d",                    "Count: %d"},
    {"REP_REQ_SERIES_FMT",  "Req serie = %.6g ohm",              "Req series = %.6g ohm"},
    {"REP_REQ_PAR_FMT",     "Req paralelo = %.6g ohm",           "Req parallel = %.6g ohm"},

    {"REP_VOC_FMT",         "Voc (V): %.6g V",                   "Voc (V): %.6g V"},
    {"REP_ISC_FMT",         "Isc (A): %.6g A",                   "Isc (A): %.6g A"},
    {"REP_FORMULAS_LABEL",  "Formulas:",                         "Formulas:"},
    {"REP_RTH_FMT",         "Resistencia Thevenin Rth = %.6g ohm","Thevenin resistance Rth = %.6g ohm"},
    {"REP_VTH_FMT",         "Tensao Thevenin Vth = %.6g V",      "Thevenin voltage Vth = %.6g V"},
    {"REP_IN_FMT",          "Corrente Norton In = %.6g A",       "Norton current In = %.6g A"},
    {"REP_RN_FMT",          "Resistencia Norton Rn = %.6g ohm",  "Norton resistance Rn = %.6g ohm"},

   
    {"REP_SECTION_THEVENIN", "Teoremas de Thevenin e Norton",    "Thevenin and Norton Theorems"},


};

const char* tr(const AppState *st, const char *key) {
    for (unsigned i = 0; i < (unsigned)(sizeof(E) / sizeof(E[0])); i++) {
        if (strcmp(E[i].k, key) == 0) {
            return (st && st->lang == LANG_PT) ? E[i].pt : E[i].en;
        }
    }
    return key;
}
