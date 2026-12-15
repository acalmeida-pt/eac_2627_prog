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

    float media;
} Aluno;

void main()
{   
    int nrAlunos=0;
    printf("Introduza o numero alunos da turma:");
    scanf("%d", &nrAlunos);

    Aluno alunos[nrAlunos];

    // inserção dados para alunos
    int i=0;
    for(i=0; i< nrAlunos; i++)
    {
        printf("Insira nome aluno:");
        scanf("%s", &alunos[i].nome);
        printf("Morada:");
        scanf("%s", &alunos[i].morada);
        printf("Localidade:");
        scanf("%s", &alunos[i].localidade);
        printf("Idade:");
        scanf("%d", &alunos[i].idade);
        printf("Nota Matematica:");
        scanf("%f", &alunos[i].nMatematica);
        printf("Nota Português:");
        scanf("%f", &alunos[i].nPortugues);
        printf("Nota Inglês:");
        scanf("%f", &alunos[i].nIngles);

        alunos[i].media = (alunos[i].nMatematica + alunos[i].nPortugues + alunos[i].nIngles)/3;
    }

    // imprimir dados dos alunos inseridos 
    for(i = 0; i<nrAlunos; i++)
    {
        printf("=======================================================\n");
        printf("NOME       :%s\n", alunos[i].nome);
        printf("MORADA     :%s\n", alunos[i].morada);
        printf("LOCALIDADE :%s\n", alunos[i].localidade);
        printf("IDADE      :%d\n", alunos[i].idade);
        printf("------------------------------------------------(notas)\n");
        printf("MATEMATICA :%.2f\n", alunos[i].nMatematica);
        printf("PORTUGUES  :%.2f\n", alunos[i].nPortugues);
        printf("INGLES     :%.2f\n", alunos[i].nIngles);
        printf("------------------------------------------------(media)\n");
        printf("                    media do aluno :%.2f\n", alunos[i].media);
        printf("=======================================================\n");
    }
}