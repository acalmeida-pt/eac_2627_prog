#include<stdio.h>

int main()
{
    float notasAlunos[5];
    // recolher 5 notas e a guardar no array
    for(int i=0; i<5; i++)
    {
        printf("Insira nota aluno %d:", i+1);
        scanf("%f", &notasAlunos[i]);
    }
    // iterar sobre o array e calcular media notas
    float somatorioNotas=0;
    for(int j=0; j<5; j++)
    {
        somatorioNotas+=notasAlunos[j];
    }
    float media = somatorioNotas/5;
    printf("Media das 5 notas: %f\n", media);
    printf("Notas superiores:\n")
    //iterar sobre array e verificar se valor na posição > media
    for(int k=0; k<5; k++)
    {
        if(notasAlunos[k]> media)
        {
            printf("Nota do Aluno %d: %f", k+1, notasAlunos[k])
        }
    }
}