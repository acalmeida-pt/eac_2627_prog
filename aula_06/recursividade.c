#include<stdio.h>

int fact(int n)
{
    if(n == 0)
        return 1;
    else
        return n*fact(n-1);
}


int main()
{
    int numero;

    printf("Insira numero:");
    scanf("%d", &numero);

    int resultadoFact = fact(numero);
    printf("Factorial de %d = %d", numero, resultadoFact);
    return 0;
}