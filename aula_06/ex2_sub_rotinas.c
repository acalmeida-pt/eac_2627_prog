#include<stdio.h>

int primo(int numero)
{
    int contadorDivisores=0;
    // 4 -> 4/3/2/1
    // 4%4 == 0  V
    // 4%3 == 0  F
    // 4%2 == 0  V
    // 4%1 == 0  V
    for(int i = numero; i>0; i--)
    {
        if(numero % i == 0)
        {
            // somar +1 ao contador divisores
            contadorDivisores++;
        }
    }

    if(contadorDivisores == 2)
    {
        return 1; // true - é numero primo
    }
    else
    {
        return 0; // false -não numero primo
    }
}

void mostra(int numero, int primo)
{
    if(primo == 1) // significa que numero é primo
        printf("Numero %d primo\n", numero);
    else
        printf("Numero %d nao primo\n", numero);
}

int main()
{
    int limite1, limite2;
    printf("Insira limite 1:");
    scanf("%d", &limite1);
    printf("Insira limite 2:");
    scanf("%d", &limite2);

    int limiteMin, limiteMax;
    if(limite1>limite2)
    {
        limiteMax = limite1;
        limiteMin = limite2;
    }
    else{
        limiteMax = limite2;
        limiteMin = limite1;
    }

    printf("Iniciar...\n");
    // [limiteMin; limiteMax]
    // [4; 13]
    for(int i= limiteMin; i<= limiteMax; i++)
    {
        // invocar função primo(numero)
        int resPrimo = primo(i);
        // apresenta resultado
        mostra(i, resPrimo);
    }

    printf("Terminou!\n");
    return 0;
}