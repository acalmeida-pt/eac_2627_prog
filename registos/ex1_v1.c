#include<stdio.h>

typedef struct aluno{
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
} Aluno;

void main()
{   
    Aluno a1;

    printf("Insira nome aluno:");
    scanf("%s", &a1.nome);
    printf("Morada:");
    scanf("%s", &a1.morada);
    printf("Localidade:");
    scanf("%s", &a1.localidade);
    printf("Idade:");
    scanf("%d", &a1.idade);
    printf("Nota Matematica:");
    scanf("%f", &a1.nMatematica);
    printf("Nota Português:");
    scanf("%f", &a1.nPortugues);
    printf("Nota Inglês:");
    scanf("%f", &a1.nIngles);

    float media = (a1.nMatematica+a1.nPortugues+a1.nIngles)/3;

    printf("=======================================================\n");
    printf("NOME       :%s\n", a1.nome);
    printf("MORADA     :%s\n", a1.morada);
    printf("LOCALIDADE :%s\n", a1.localidade);
    printf("IDADE      :%d\n", a1.idade);
    printf("------------------------------------------------(notas)\n");
    printf("MATEMATICA :%.2f\n", a1.nMatematica);
    printf("PORTUGUES  :%.2f\n", a1.nPortugues);
    printf("INGLES     :%.2f\n", a1.nIngles);
    printf("------------------------------------------------(media)\n");
    printf("                    media do aluno :%.2f\n", media);
    printf("=======================================================\n");
}