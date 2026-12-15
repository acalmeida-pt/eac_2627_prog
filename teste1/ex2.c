#include<stdio.h>

void main()
{
    int golosMarcados, golosSofridos;
    int totalGolosMarcados=0, totalGolosSofridos=0;
    int nrJogos;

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
            printf("Venceu");
        else if(golosMarcados == golosSofridos)
            printf("Empatou");
        else
            printf("Perdeu");
    }

    printf("Total golos marcados: %d \n", totalGolosMarcados);
    printf("Total golos sofridos: %d \n", totalGolosSofridos); 
}