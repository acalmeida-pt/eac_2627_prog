#include<stdio.h>

int main()
{
    int tabuada [10][10];

    for(int y=0; y<10; y++)
    {
        for(int x = 0; x<10; x++)
        {
            tabuada [y][x] = (y+1)*(x+1);
            printf("[%d]x[%d] = %d\n", y+1, x+1, tabuada [y][x]);
        }
    }
}