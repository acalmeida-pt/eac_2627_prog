#include<stdio.h>
                    
char * FirstVogal (char* s)
{
    while(*s != '\0')
    {
        if(*s == 'a' || *s=='e'|| *s == 'i' || *s=='o' || *s == 'u' ||
           *s == 'A' || *s=='E'|| *s == 'I' || *s=='O' || *s == 'U')
        {
            return s; //0013
        }
        s++;
    }

    return NULL;
}

int main()
{
    char palavra [25];
    // [b-c-d-e-\0]
    // [0010- 0011- 0012-0013-...-\0]
    printf("Introduza uma palavra");
    scanf("%s", &palavra);

    char *resultado = FirstVogal(palavra);
    if(resultado == NULL)
        printf("Nenhuma vogal encontrada!");
    else
        printf("Primeira vogal: %c", *resultado); //0013

    return 0;
}