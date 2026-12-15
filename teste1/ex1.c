#include<stdio.h>

void main()
{
    int golosMarcados, golosSofridos;

    printf("Insira golos marcados:");
    scanf("%d", &golosMarcados);

    printf("Insira golos sofridos:");
    scanf("%d", &golosSofridos);

    if(golosMarcados> golosSofridos)
        printf("Venceu");
    else if(golosMarcados == golosSofridos)
        printf("Empatou");
    else
        printf("Perdeu");
}