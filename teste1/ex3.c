#include<stdio.h>

void main()
{
    int golosMarcados, golosSofridos;
    int totalGolosMarcados=0, totalGolosSofridos=0;
    int nrJogos;
    int totalVitorias=0, totalDerrotas=0, totalEmpates=0;
    int jogoMaiorDifGolos, maiorDifGolos=0;

    printf("Insira numero jogos realizados:");
    scanf("%d", &nrJogos);

    for(int i=0; i<5;i++)
    {
        printf("Insira golos marcados:");
        scanf("%d", &golosMarcados);
        totalGolosMarcados+=golosMarcados;

        printf("Insira golos sofridos:");
        scanf("%d", &golosSofridos);
        totalGolosSofridos += golosSofridos;

        if(golosMarcados> golosSofridos)
        {
            printf("Venceu");
            totalVitorias++;
        }
        else if(golosMarcados == golosSofridos)
        {
            printf("Empatou");
            totalEmpates++;
        }
        else
        {
            printf("Perdeu");
            totalDerrotas++;
        }

        int difGolos= golosMarcados-golosSofridos;
        if(difGolos<0)
            difGolos=difGolos*-1;

        if(difGolos> maiorDifGolos)
        {
            maiorDifGolos = difGolos;
            jogoMaiorDifGolos = i+1;
        }
    }

    printf("Total golos marcados: %d \n", totalGolosMarcados);
    printf("Total golos sofridos: %d \n", totalGolosSofridos); 
    printf("---- Resultados------\n");
    printf(" %d - Vitorias\n", totalVitorias);
    printf(" %d - Empate\n", totalEmpates);
    printf(" %d - Derrotas\n", totalDerrotas);
    printf("Jogo %d teve a maior diferença golos", jogoMaiorDifGolos);
}