#include<stdio.h>

void main()
{
    //nome
    char nome [50];
    //morada
    char morada [50];
    //localidade
    char localidade [50];
    //idade
    int idade;
    //nota matematica
    float nMatematica;
    //nota português
    float nPortugues;
    //nota inglês
    float nIngles;

    printf("Insira nome aluno:");
    scanf("%s", &nome);
    printf("Morada:");
    scanf("%s", &morada);
    printf("Localidade:");
    scanf("%s", &localidade);
    printf("Idade:");
    scanf("%d", &idade);
    printf("Nota Matematica:");
    scanf("%f", &nMatematica);
    printf("Nota Português:");
    scanf("%f", &nPortugues);
    printf("Nota Inglês:");
    scanf("%f", &nIngles);
}