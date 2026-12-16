/* === PROJETO INTEGRADO - CTESP EAC ===
   AUTORES: Equipa "Condensadores"
   DATA: 2025/2026
*/

// --- BIBLIOTECAS ---
#include <stdio.h>      // Standard Input/Output: Entrada e saída de dados.
#include <stdlib.h>     // Standard Library: Funções gerais (system, conversões).
#include <math.h>       // Matemática: Funções avançadas (pow, log10, sin, asin).
#include <string.h>     // Strings: Manipulação de cadeias de caracteres.
#include <time.h>       // Tempo: Obtenção de data/hora do sistema.
#include <windows.h>    // Windows: Interface com o sistema operativo (ShellExecute).

// --- DEFINIÇÕES ---
#ifndef M_PI            // Definição de PI caso não exista na biblioteca.
#define M_PI 3.14159265358979323846 
#endif

// --- FUNÇÃO AUXILIAR GLOBAL: LIMPEZA DE BUFFER ---
// Limpa o buffer de entrada para evitar erros de leitura subsequentes
// removendo caracteres residuais como o '\n'.
void clear_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF); 
}

// =================================================================================
// MÓDULO 1: CALCULADORA DE RESISTÊNCIAS
// =================================================================================
// Função principal do módulo de resistências.
int modulo_resistencias(int lang) {
    int opcao, n, i; // Variáveis locais de controlo.
    float R, Req;    // Variáveis de ponto flutuante para cálculos.
    char escolha;    // Variável para seleção de opções.

    do { // Loop de execução do menu.
        
        // Verifica se a língua é Português (1)
        if (lang == 1) {
            printf("\n=== CALCULADORA DE RESISTENCIAS ===\n");
            printf("1 - Serie\n");                           
            printf("2 - Paralelo\n");                        
            printf("3 - Trocar idioma\n");                   
            printf("0 - Voltar\n");                          
            printf("Opcao: ");                               
        } else { // Se não for 1 (Inglês)
            printf("\n=== RESISTOR CALCULATOR ===\n");
            printf("1 - Series\n");
            printf("2 - Parallel\n");
            printf("3 - Change language\n");
            printf("0 - Back\n");
            printf("Option: ");
        }
        
        // Validação de entrada numérica.
        if (scanf("%d", &opcao) != 1) opcao = -1; 
        clear_buffer(); 

        if (opcao == 0) break; // Sai do módulo.

        // Opção 3: Troca de Idioma
        if (opcao == 3) {
            if (lang == 1) printf("Novo idioma (P/E): "); else printf("New language (P/E): ");
            scanf(" %c", &escolha); 
            clear_buffer();         
            lang = (escolha == 'E' || escolha == 'e') ? 2 : 1;
            continue; // Reinicia o menu com o novo idioma.
        }

        // Opção 1: Cálculo Série
        if (opcao == 1) { 
            if (lang == 1) printf("Quantas resistencias? "); else printf("How many resistors? ");
            scanf("%d", &n); 
            clear_buffer();  
            
            if (n < 1) continue; 

            Req = 0.0; 
            for (i = 1; i <= n; i++) { 
                if (lang == 1) printf("R%d (ohm): ", i); else printf("R%d (ohm): ", i);
                scanf("%f", &R); 
                clear_buffer();
                Req += R; // Soma acumulativa.
            }
            
            if (lang == 1) printf(">>> Req Serie = %.2f ohm\n", Req);
            else printf(">>> Req Series = %.2f ohm\n", Req);
            
            if(lang==1) printf("(Enter...)"); else printf("(Enter...)"); 
            getchar(); 
        }
        // Opção 2: Cálculo Paralelo
        else if (opcao == 2) { 
            if (lang == 1) printf("Quantas resistencias? "); else printf("How many resistors? ");
            scanf("%d", &n);
            clear_buffer();
            if (n < 2) continue; 

            float soma_inversos = 0.0; 
            for (i = 1; i <= n; i++) { 
                if (lang == 1) printf("R%d (ohm): ", i); else printf("R%d (ohm): ", i);
                scanf("%f", &R);
                clear_buffer();
                // Proteção contra divisão por zero.
                if (R > 0) soma_inversos += 1.0 / R; 
            }
            
            if (soma_inversos > 0) Req = 1.0 / soma_inversos; else Req = 0;
            
            if (lang == 1) printf(">>> Req Paralelo = %.2f ohm\n", Req);
            else printf(">>> Req Parallel = %.2f ohm\n", Req);

            if(lang==1) printf("(Enter...)"); else printf("(Enter...)");
            getchar();
        }

    } while (opcao != 0); 
    
    return lang; // Retorna o estado do idioma.
}

// =================================================================================
// MÓDULO 2: CÓDIGO DE CORES
// =================================================================================
// Apresenta o menu de cores disponível.
void mostrar_menu_cores(int lang) {
    if (lang == 1) {
        printf("0-Preto 1-Castanho 2-Vermelho 3-Laranja 4-Amarelo 5-Verde\n");
        printf("6-Azul 7-Violeta 8-Cinza 9-Branco 10-Ouro 11-Prata\n");
    } else {
        printf("0-Black 1-Brown 2-Red 3-Orange 4-Yellow 5-Green\n");
        printf("6-Blue 7-Violet 8-Grey 9-White 10-Gold 11-Silver\n");
    }
}

// Função para leitura e validação da cor inserida.
int ler_cor(int lang, const char* banda) {
    int cor; 
    do { 
        printf("\n--- %s ---\n", banda); 
        mostrar_menu_cores(lang);       
        printf(">> ");
        
        if (scanf("%d", &cor) != 1) { clear_buffer(); cor = -1; } 
        else clear_buffer();
        
        if (cor >= 0 && cor <= 11) return cor; 
        
        if (lang == 1) printf("Opcao invalida!\n"); else printf("Invalid option!\n");
    } while (1); 
}

// Converte índice numérico para string (Nome da cor).
const char* cor_str(int d, int lang) {
    static const char* pt[] = {"Preto","Castanho","Vermelho","Laranja","Amarelo","Verde","Azul","Violeta","Cinza","Branco","Ouro","Prata"};
    static const char* en[] = {"Black","Brown","Red","Orange","Yellow","Green","Blue","Violet","Grey","White","Gold","Silver"};
    
    if(d>=0 && d<=11) return (lang==1) ? pt[d] : en[d];
    return "N/A"; 
}

int modulo_cores(int lang) {
    int opcao;
    char escolha;

    do {
        // Menu do Módulo de Cores
        if (lang == 1) {
            printf("\n=== CODIGO DE CORES ===\n");
            printf("1 - Cores -> Valor\n");
            printf("2 - Valor -> Cores (Gera PDF)\n");
            printf("3 - Trocar idioma\n");
            printf("0 - Voltar\nOpcao: ");
        } else {
            printf("\n=== COLOR CODES ===\n");
            printf("1 - Colors -> Value\n");
            printf("2 - Value -> Colors (Gen PDF)\n");
            printf("3 - Lang\n0 - Back\nOption: ");
        }
        
        if (scanf("%d", &opcao) != 1) opcao = -1;
        clear_buffer();

        if (opcao == 0) break;
        if (opcao == 3) { 
            if (lang == 1) printf("Novo idioma (P/E): "); else printf("New language (P/E): ");
            scanf(" %c", &escolha);
            clear_buffer();
            lang = (escolha == 'E' || escolha == 'e') ? 2 : 1;
            continue;
        }

        // --- OPÇÃO 1: Cores -> Valor ---
        if (opcao == 1) {
            int bandas;
            if (lang == 1) printf("Bandas (4/5): "); else printf("Bands (4/5): ");
            scanf("%d", &bandas); clear_buffer();
            
            if (bandas != 4 && bandas != 5) continue;

            // Leitura das bandas
            int d1 = ler_cor(lang, "Banda 1");
            int d2 = ler_cor(lang, "Banda 2");
            int d3 = 0;
            if (bandas == 5) d3 = ler_cor(lang, "Banda 3"); 
            
            int mult = ler_cor(lang, "Multiplicador");
            int tol = ler_cor(lang, "Tolerancia");

            double val;
            double multiplier = (mult < 10) ? pow(10, mult) : (mult == 10 ? 0.1 : 0.01);

            if (bandas == 4) val = (d1 * 10 + d2) * multiplier; 
            else val = (d1 * 100 + d2 * 10 + d3) * multiplier;

            if (lang == 1) printf("\n>>> Valor: %.2f Ohm\n", val);
            else printf("\n>>> Value: %.2f Ohm\n", val);
            getchar(); 
        }

        // --- OPÇÃO 2: Valor -> Cores ---
        if (opcao == 2) {
            double valor_input;
            int nbandas;

            if (lang == 1) printf("Bandas (4/5): "); else printf("Bands (4/5): ");
            scanf("%d", &nbandas); clear_buffer();
            
            if (lang == 1) printf("Valor (Ohms): "); else printf("Value (Ohms): ");
            scanf("%lf", &valor_input); clear_buffer();

            // Cálculo inverso (Valor -> Cor):
            int expoente = (int)floor(log10(valor_input));
            int mult_code = (nbandas == 4) ? expoente - 1 : expoente - 2;
            
            if(mult_code < 0) mult_code = 10;
            if(mult_code > 9 && mult_code != 10) mult_code = 9;

            double valor_digitos = valor_input / pow(10, (mult_code == 10 ? -1 : mult_code));
            int digitos_int = (int)round(valor_digitos);

            int d1, d2, d3 = -1, tol = 10; 

            if (nbandas == 4) {
                d1 = digitos_int / 10; 
                d2 = digitos_int % 10; 
            } else {
                d1 = digitos_int / 100;
                d2 = (digitos_int / 10) % 10;
                d3 = digitos_int % 10;
                tol = 1; 
            }

            if(lang==1) printf(">>> Cores: %s %s %s\n", cor_str(d1,lang), cor_str(d2,lang), cor_str(mult_code,lang));
            else printf(">>> Colors: %s %s %s\n", cor_str(d1,lang), cor_str(d2,lang), cor_str(mult_code,lang));

            // --- PERSISTÊNCIA DE DADOS ---
            // Armazena dados para processamento no módulo de PDF.
            FILE *f = fopen("dados_cores.txt", "w");
            if (f) {
                fprintf(f, "%.2f %d %d %d %d %d %d", valor_input, nbandas, d1, d2, d3, mult_code, tol);
                fclose(f); 
                if(lang==1) printf("[Dados guardados para Relatorio PDF]\n");
                else printf("[Data saved for PDF Report]\n");
            }
            if(lang==1) printf("(Enter...)"); else printf("(Enter...)");
            getchar();
        }

    } while (opcao != 0);
    return lang;
}

// =================================================================================
// MÓDULO 3: LEI DAS MALHAS
// =================================================================================
// Função de cálculo numérico (Regra de Cramer).
void resolver_malhas_calc(int lang, int n, double m[3][4], double I[3]) {
    double detP, det1, det2, det3; 

    if (n == 1) { // 1 Malha
        if (m[0][0] != 0) I[0] = m[0][3] / m[0][0];
    } else if (n == 2) { // 2 Malhas
        detP = (m[0][0] * m[1][1]) - (m[0][1] * m[1][0]);
        if (detP != 0) { 
            det1 = (m[0][3] * m[1][1]) - (m[0][1] * m[1][3]);
            det2 = (m[0][0] * m[1][3]) - (m[0][3] * m[1][0]);
            I[0] = det1/detP; I[1] = det2/detP;
        }
    } else if (n == 3) { // 3 Malhas (Sarrus)
        detP = m[0][0]*(m[1][1]*m[2][2]-m[2][1]*m[1][2]) - m[0][1]*(m[1][0]*m[2][2]-m[2][0]*m[1][2]) + m[0][2]*(m[1][0]*m[2][1]-m[2][0]*m[1][1]);
        if (detP != 0) {
             det1 = m[0][3]*(m[1][1]*m[2][2]-m[2][1]*m[1][2]) - m[0][1]*(m[1][3]*m[2][2]-m[2][3]*m[1][2]) + m[0][2]*(m[1][3]*m[2][1]-m[2][3]*m[1][1]);
             det2 = m[0][0]*(m[1][3]*m[2][2]-m[2][3]*m[1][2]) - m[0][3]*(m[1][0]*m[2][2]-m[2][0]*m[1][2]) + m[0][2]*(m[1][0]*m[2][3]-m[2][0]*m[1][3]);
             det3 = m[0][0]*(m[1][1]*m[2][3]-m[2][1]*m[1][3]) - m[0][1]*(m[1][0]*m[2][3]-m[2][0]*m[1][3]) + m[0][3]*(m[1][0]*m[2][1]-m[2][0]*m[1][1]);
             I[0]=det1/detP; I[1]=det2/detP; I[2]=det3/detP;
        }
    }
}

int modulo_malhas(int lang) {
    int opcao, n_malhas;
    char escolha;

    do {
        if (lang == 1) {
            printf("\n=== LEI DAS MALHAS ===\n1 - Resolver (1-3 malhas)\n2 - Trocar idioma\n0 - Voltar\nOpcao: ");
        } else {
            printf("\n=== MESH ANALYSIS ===\n1 - Solve (1-3 meshes)\n2 - Change language\n0 - Back\nOption: ");
        }
        
        if (scanf("%d", &opcao) != 1) opcao = -1;
        clear_buffer();

        if (opcao == 0) break;
        if (opcao == 2) { 
             if (lang == 1) printf("Novo idioma (P/E): "); else printf("New language (P/E): ");
             scanf(" %c", &escolha); clear_buffer();
             lang = (escolha == 'E' || escolha == 'e') ? 2 : 1;
             continue;
        }

        if (opcao == 1) {
            if (lang == 1) printf("N. Malhas (1-3): "); else printf("N. Meshes (1-3): ");
            scanf("%d", &n_malhas); clear_buffer();
            if (n_malhas < 1 || n_malhas > 3) continue; 

            // Matriz do sistema
            double m[3][4] = {0}; 
            double I[3] = {0};    

            for(int i=0; i<n_malhas; i++) {
                if(lang==1) printf("Malha %d - R Total: ", i+1); else printf("Mesh %d - R Total: ", i+1);
                scanf("%lf", &m[i][i]); 
                
                if(lang==1) printf("Malha %d - Fontes (V): ", i+1); else printf("Mesh %d - Sources (V): ", i+1);
                scanf("%lf", &m[i][3]); 

                for(int j=0; j<n_malhas; j++) {
                    if (i!=j) { 
                        if(lang==1) printf("R partilhada com Malha %d: ", j+1); else printf("R shared with Mesh %d: ", j+1);
                        double r; scanf("%lf", &r);
                        m[i][j] = -r; 
                    }
                }
            }
            resolver_malhas_calc(lang, n_malhas, m, I);
            
            printf("\n--- RESULT ---\n");
            for(int i=0; i<n_malhas; i++) printf("I%d = %.4f A\n", i+1, I[i]);
            printf("(Enter...)"); getchar(); getchar(); 
        }
    } while (opcao != 0);
    return lang;
}

// =================================================================================
// MÓDULO 4: GERADOR DE SINAIS (Gnuplot)
// =================================================================================
int modulo_gerador(int lang) {
    int opcao_onda;
    char escolha;
    double amplitude, frequencia, periodo;
    int num_pontos = 1000; 

    do {
        if (lang == 1) {
            printf("\n=== GERADOR SINAIS (Gnuplot) ===\n1-Sinusoidal 2-Quadrada 3-Triangular\n4-Idioma 0-Voltar\nOpcao: ");
        } else {
            printf("\n=== SIGNAL GEN (Gnuplot) ===\n1-Sine 2-Square 3-Triangle\n4-Lang 0-Back\nOption: ");
        }
        
        if (scanf("%d", &opcao_onda) != 1) opcao_onda = -1;
        clear_buffer();

        if (opcao_onda == 0) break;
        if (opcao_onda == 4) {
             if (lang == 1) printf("Novo idioma (P/E): "); else printf("New language (P/E): ");
             scanf(" %c", &escolha); clear_buffer();
             lang = (escolha == 'E' || escolha == 'e') ? 2 : 1;
             continue;
        }

        if (lang == 1) printf("Amplitude (V): "); else printf("Amplitude (V): ");
        scanf("%lf", &amplitude);
        if (lang == 1) printf("Frequencia (Hz): "); else printf("Frequency (Hz): ");
        scanf("%lf", &frequencia);
        clear_buffer();

        periodo = 1.0 / frequencia; 

        // --- INTERFACE COM GNUPLOT ---
        // Abre um pipe para comunicação com o processo Gnuplot.
        FILE *gnuplot = _popen("gnuplot -persistent", "w");
        if (!gnuplot) { 
             printf("Gnuplot nao encontrado/not found.\n");
             continue;
        }

        // Envio de comandos para o processo Gnuplot
        fprintf(gnuplot, "set grid\nset title 'Signal Generator'\n");
        fprintf(gnuplot, "set xrange [0:%lf]\n", 3 * periodo);
        fprintf(gnuplot, "plot '-' with lines lw 2 title 'Signal'\n");

        for (int i = 0; i < num_pontos; i++) {
            double t = (double)i / (num_pontos - 1) * (3 * periodo);
            double y = 0;
            switch (opcao_onda) {
                case 1: y = amplitude * sin(2 * M_PI * frequencia * t); break;
                case 2: y = (sin(2 * M_PI * frequencia * t) >= 0) ? amplitude : -amplitude; break;
                case 3: y = (2 * amplitude / M_PI) * asin(sin(2 * M_PI * frequencia * t)); break;
            }
            fprintf(gnuplot, "%lf %lf\n", t, y);
        }
        fprintf(gnuplot, "e\n"); 
        _pclose(gnuplot); 
        
        if(lang==1) printf("Grafico gerado!\n(Enter...)"); else printf("Graph generated!\n(Enter...)");
        getchar();

    } while (opcao_onda != 0);
    return lang;
}

// =================================================================================
// MÓDULO 5: DIMENSIONAMENTO
// =================================================================================
int modulo_dimensionamento(int lang) {
    int opcao;
    char escolha;
    double pot, ten, comp;
    double I, S;
    int disj = 0;
    double cabo = 0.0;
    
    // Arrays estáticos com valores comerciais.
    int tab_d[] = {6,10,16,20,25,32,40,50,63}; 
    double tab_c[] = {1.5, 2.5, 4.0, 6.0, 10.0, 16.0, 25.0, 35.0}; 

    do {
        if (lang == 1) {
            printf("\n=== DIMENSIONAMENTO ===\n1 - Calcular\n2 - Trocar idioma\n0 - Voltar\nOpcao: ");
        } else {
            printf("\n=== SIZING ===\n1 - Calculate\n2 - Lang\n0 - Back\nOption: ");
        }
        
        if (scanf("%d", &opcao) != 1) opcao = -1;
        clear_buffer();

        if (opcao == 0) break;
        if (opcao == 2) {
             if (lang == 1) printf("Novo idioma (P/E): "); else printf("New language (P/E): ");
             scanf(" %c", &escolha); clear_buffer();
             lang = (escolha == 'E' || escolha == 'e') ? 2 : 1;
             continue;
        }

        if (opcao == 1) {
            if(lang==1) printf("Potencia (W): "); else printf("Power (W): "); scanf("%lf", &pot);
            if(lang==1) printf("Tensao (V): "); else printf("Voltage (V): "); scanf("%lf", &ten);
            if(lang==1) printf("Comprimento (m): "); else printf("Length (m): "); scanf("%lf", &comp);
            clear_buffer();

            // 1. Cálculo da Corrente
            I = pot / ten;
            
            // 2. Escolha do Disjuntor 
            disj = 0;
            for(int i=0; i<9; i++) if(tab_d[i] > I) { disj=tab_d[i]; break; }
            
            // 3. Cálculo do Cabo (Queda máx 3%)
            double queda = ten * 0.03;
            S = (2 * comp * I * 0.0172) / queda; 
            
            // 4. Escolha do Cabo
            cabo = 0.0;
            for(int i=0; i<8; i++) if(tab_c[i] >= S) { cabo=tab_c[i]; break; }

            if(lang==1) printf("Resultados: I=%.2fA, Disj=%dA, Cabo=%.1fmm2\n", I, disj, cabo);
            else printf("Results: I=%.2fA, Breaker=%dA, Cable=%.1fmm2\n", I, disj, cabo);

            // Exportação para PDF
            FILE *f = fopen("dados_temp.txt", "w");
            if(f) {
                fprintf(f, "%.2f %.2f %.2f %.2f %d %.1f", pot, ten, comp, I, disj, cabo);
                fclose(f);
                if(lang==1) printf("[Guardado para PDF]\n"); else printf("[Saved for PDF]\n");
            }
            getchar();
        }
    } while (opcao != 0);
    return lang;
}

// =================================================================================
// MÓDULO 6: RELATÓRIOS PDF
// =================================================================================
typedef struct { double r, g, b; } CorRGB;

// Conversão de índice para RGB
CorRGB obter_rgb(int c) {
    CorRGB cores[] = {{0,0,0},{0.6,0.3,0},{1,0,0},{1,0.6,0},{1,1,0},{0,0.8,0},{0,0,1},{0.5,0,0.5},{0.5,0.5,0.5},{1,1,1},{0.8,0.7,0.1},{0.75,0.75,0.75}};
    if (c<0||c>11) return (CorRGB){0.9,0.9,0.9}; 
    return cores[c];
}

// Função para geração do ficheiro PDF
void criar_pdf_grafico(const char* fn, const char* titulo, const char* cont[], int n, int c1, int c2, int c3, int cm, int ct) {
    FILE *f = fopen(fn, "wb"); 
    if (!f) return;
    
    // Cabeçalho PDF
    fprintf(f, "%%PDF-1.1\n1 0 obj\n<< /Type /Font /Subtype /Type1 /Name /F1 /BaseFont /Helvetica >>\nendobj\n");
    fprintf(f, "2 0 obj\n<< /Length 3 0 R >>\nstream\n");
    
    fprintf(f, "BT\n/F1 16 Tf\n50 750 Td\n(%s) Tj\nET\n", titulo); // Título
    
    int y = (c1 != -1) ? 550 : 720; 
    fprintf(f, "BT\n/F1 12 Tf\n50 %d Td\n15 TL\n", y);
    
    for(int i=0; i<n; i++) fprintf(f, "(%s) Tj\nT*\n", cont[i]);
    fprintf(f, "ET\n"); // End Text

    if (c1 != -1) {
        // Corpo da resistência
        fprintf(f, "0.9 0.85 0.75 rg\n200 620 200 60 re\nf\n");
        // Contornos
        fprintf(f, "0 0 0 RG\n2 w\n150 650 m 200 650 l S\n400 650 m 450 650 l S\n200 620 200 60 re S\n");
        
        // Bandas
        int x=220; CorRGB c;
        c=obter_rgb(c1); fprintf(f,"%.2f %.2f %.2f rg\n%d 620 15 60 re\nf\n",c.r,c.g,c.b,x); x+=30; 
        c=obter_rgb(c2); fprintf(f,"%.2f %.2f %.2f rg\n%d 620 15 60 re\nf\n",c.r,c.g,c.b,x); x+=30; 
        if(c3!=-1){ c=obter_rgb(c3); fprintf(f,"%.2f %.2f %.2f rg\n%d 620 15 60 re\nf\n",c.r,c.g,c.b,x); x+=30; } 
        c=obter_rgb(cm); fprintf(f,"%.2f %.2f %.2f rg\n%d 620 15 60 re\nf\n",c.r,c.g,c.b,x); 
        c=obter_rgb(ct); fprintf(f,"%.2f %.2f %.2f rg\n360 620 15 60 re\nf\n",c.r,c.g,c.b); 
    }
    // Rodapé e tabela XREF (Estrutura obrigatória do PDF).
    fprintf(f, "\nendstream\nendobj\n3 0 obj\n2000\nendobj\n4 0 obj\n<< /Type /Page /Parent 5 0 R /Resources << /Font << /F1 1 0 R >> >> /MediaBox [0 0 595 842] /Contents 2 0 R >>\nendobj\n");
    fprintf(f, "5 0 obj\n<< /Type /Pages /Kids [4 0 R] /Count 1 >>\nendobj\n6 0 obj\n<< /Type /Catalog /Pages 5 0 R >>\nendobj\nxref\n0 7\n0000000000 65535 f \n0000000010 00000 n \n0000000079 00000 n \n0000000173 00000 n \n0000000300 00000 n \n0000000380 00000 n \n0000000430 00000 n \ntrailer\n<< /Size 7 /Root 6 0 R >>\nstartxref\n480\n%%%%EOF\n");
    fclose(f);
}

int modulo_relatorios(int lang) {
    int opcao; char escolha;
    char linhas[20][100]; 
    const char* ptr[20];  
    char data[20];
    
    // Obtenção da data atual.
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(data, "%02d-%02d-%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900); 

    do {
        if(lang==1) printf("\n=== RELATORIOS PDF ===\n1-Cores (Ler Ficheiro)\n2-Material (Ler Ficheiro)\n3-Idioma\n0-Voltar\nOpcao: ");
        else printf("\n=== PDF REPORTS ===\n1-Colors (Read File)\n2-Material (Read File)\n3-Lang\n0-Back\nOption: ");
        
        if (scanf("%d", &opcao) != 1) opcao = -1;
        clear_buffer();

        if (opcao==0) break;
        if (opcao==3) { 
            if (lang == 1) printf("Novo idioma (P/E): "); else printf("New language (P/E): ");
            scanf(" %c", &escolha); clear_buffer();
            lang = (escolha == 'E' || escolha == 'e') ? 2 : 1;
            continue;
        }

        // OPÇÃO 1: Cores
        if (opcao==1) {
            FILE *f = fopen("dados_cores.txt", "r"); 
            if (!f) { printf("Sem dados de cores! Corra o Modulo 2.\n"); continue; }
            
            double val; int nb, d1, d2, d3, cm, ct;
            fscanf(f, "%lf %d %d %d %d %d %d", &val, &nb, &d1, &d2, &d3, &cm, &ct);
            fclose(f);

            int l=0;
            sprintf(linhas[l++], "DATA: %s", data);
            sprintf(linhas[l++], "------------------");
            sprintf(linhas[l++], "VALOR: %.2f Ohm", val);
            sprintf(linhas[l++], "BANDAS: %d", nb);
            sprintf(linhas[l++], "------------------");
            for(int i=0; i<l; i++) ptr[i]=linhas[i]; 
            
            criar_pdf_grafico("Relatorio_Cores.pdf", "CODIGO CORES", ptr, l, d1, d2, d3, cm, ct);
            printf("PDF Cores Gerado!\n"); getchar();
        }

        // OPÇÃO 2: Material
        if (opcao==2) {
            FILE *f = fopen("dados_temp.txt", "r");
            if (!f) { printf("Sem dados de material! Corra o Modulo 5.\n"); continue; }
            double pot, ten, comp, I, cab; int disj;
            fscanf(f, "%lf %lf %lf %lf %d %lf", &pot, &ten, &comp, &I, &disj, &cab);
            fclose(f);

            int l=0;
            sprintf(linhas[l++], "DATA: %s", data);
            sprintf(linhas[l++], "PROJETO ELETRICO");
            sprintf(linhas[l++], "------------------");
            sprintf(linhas[l++], "Pot: %.0fW | Ten: %.0fV", pot, ten);
            if(disj>0) sprintf(linhas[l++], "Disjuntor: %dA", disj); else sprintf(linhas[l++], "Disj: Industrial");
            if(cab>0) sprintf(linhas[l++], "Cabo: %.1fmm2", cab); else sprintf(linhas[l++], "Cabo: Especial");
            for(int i=0; i<l; i++) ptr[i]=linhas[i];
            
            criar_pdf_grafico("Relatorio_Material.pdf", "MATERIAL LIST", ptr, l, -1,-1,-1,-1,-1);
            printf("PDF Material Gerado!\n"); getchar();
        }
    } while (opcao != 0);
    return lang;
}

// =================================================================================
// MÓDULO 7: MOTOR DE BUSCA (ShellExecute)
// =================================================================================
int modulo_pesquisa(int lang) { 
    int opcao; char escolha; char valor[100]; char url[500]; const char* base;

    do {
        if(lang==1) printf("\n=== PESQUISA (MOUSER/FARNELL) ===\n1-Resistencias\n2-Disjuntores\n3-Capacitores\n4-Transistores\n5-Indutores\n6-Diodos\n7-ICs\n8-Geral\n9-Idioma\n0-Voltar\nOpcao: ");
        else printf("\n=== SEARCH (MOUSER/FARNELL) ===\n1-Resistors\n2-Breakers\n3-Capacitors\n4-Transistors\n5-Inductors\n6-Diodes\n7-ICs\n8-General\n9-Lang\n0-Back\nOption: ");
        
        if (scanf("%d", &opcao) != 1) opcao = -1;
        clear_buffer();

        if (opcao==0) break;
        if (opcao==9) { 
            if (lang == 1) printf("Novo idioma (P/E): "); else printf("New language (P/E): ");
            scanf(" %c", &escolha); clear_buffer();
            lang = (escolha == 'E' || escolha == 'e') ? 2 : 1;
            continue;
        }

        switch(opcao) {
            case 1: base="https://pt.farnell.com/c/passive-components/resistors-fixed-value/through-hole-resistors?resistance="; break;
            case 2: base="https://pt.farnell.com/c/circuit-protection/circuit-breakers/thermal-magnetic-circuit-breakers?current-rating="; break;
            case 3: base="https://pt.farnell.com/c/semiconductors-discretes/transistors/bipolar-transistors/bipolar-rf-transistors/prl/resultados?collector-emitter-voltage-max="; break;
            case 4: base="https://pt.farnell.com/c/semiconductors-discretes/transistors/bipolar-transistors/bipolar-rf-transistors/prl/resultados?collector-emitter-voltage-max="; break;
            case 5: base="https://pt.farnell.com/c/passive-components/inductors/prl/resultados?inductance="; break;
            case 6: base="https://pt.farnell.com/c/semiconductors-discretes/diodes-rectifiers/current-regulator-diodes?peak-operating-voltage="; break;
            case 7: base="https://pt.farnell.com/w/search?ICID=I-HP-PC-EMBEDDED_SYSTEMS-SEP24&st=embedded-systems"; break;
            case 8: base="https://pt.farnell.com/"; break;
            default: continue;
        }

        if(lang==1) printf("Valor (ex: 10k, 16A): "); else printf("Value (ex: 10k, 16A): ");
        scanf("%[^\n]s", valor); 
        clear_buffer();

        strcpy(url, base);
        strcat(url, valor);
        
        if(lang==1) printf(">>> A abrir browser...\n"); else printf(">>> Opening browser...\n");
        ShellExecute(NULL, "open", url, NULL, NULL, SW_SHOWNORMAL);
        getchar();

    } while (opcao != 0);
    return lang;
}

// =================================================================================
// MENU PRINCIPAL (MAIN)
// =================================================================================
// Função Principal
int main() {
    int opcao, lang = 1; // Padrão: Português
    char escolha;

    while (1) { // Loop principal do programa.
        
        #ifdef _WIN32
            system("cls"); 
        #else
            system("clear"); 
        #endif

        printf("Escolha o idioma / Choose language (P/E): ");
        scanf(" %c", &escolha); clear_buffer();
        lang = (escolha == 'E' || escolha == 'e') ? 2 : 1;

        do { 
            #ifdef _WIN32
                system("cls");
            #else
                system("clear");
            #endif

            if (lang == 1) {
                printf("\n=== PROJETO INTEGRADO - Condensadores ===\n");
                printf("1 - Calculadora Resistencias\n");
                printf("2 - Codigo de Cores\n");
                printf("3 - Lei das Malhas\n");
                printf("4 - Gerador de Sinais\n");
                printf("5 - Dimensionamento Material\n");
                printf("6 - Relatorios PDF\n");
                printf("7 - Pesquisa Componentes\n");
                printf("10- Mudar Idioma\n");
                printf("0 - Sair\nOpcao: ");
            } else {
                printf("\n=== INTEGRATED PROJECT - Condensadores ===\n");
                printf("1 - Resistor Calculator\n");
                printf("2 - Color Codes\n");
                printf("3 - Mesh Analysis\n");
                printf("4 - Signal Generator\n");
                printf("5 - Material Sizing\n");
                printf("6 - PDF Reports\n");
                printf("7 - Component Search\n");
                printf("10- Change Lang\n");
                printf("0 - Exit\nOption: ");
            }
            
            if (scanf("%d", &opcao) != 1) opcao = -1;
            clear_buffer();

            if (opcao == 0) { // Opção de saída.
                if (lang == 1) printf("Fim do programa.\n");
                else printf("Program ended.\n");
                return 0; 
            }
            if (opcao == 10) break; 

            // Seleção do módulo a executar.
            switch (opcao) {
                case 1: lang = modulo_resistencias(lang); break;
                case 2: lang = modulo_cores(lang); break;
                case 3: lang = modulo_malhas(lang); break;
                case 4: lang = modulo_gerador(lang); break;
                case 5: lang = modulo_dimensionamento(lang); break;
                case 6: lang = modulo_relatorios(lang); break;
                case 7: lang = modulo_pesquisa(lang); break;
                default: 
                    if(lang==1) printf("Opcao invalida!\n"); else printf("Invalid option!\n");
                    getchar();
            }

        } while (opcao != 10); 
    }
    return 0;
}