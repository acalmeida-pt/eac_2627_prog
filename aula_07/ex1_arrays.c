#include<stdio.h>

int main()
{
    int nums[10];
    
    // escrever no array
    for(int i=0; i<=9; i++)
    {
       if(i==0)
        nums[i]=100;
       else
        nums[i] = nums[i-1] + 10;

        // nums[i] = 100+i*10;
    }

    // imprimir no array
    for(int j = 0; j<=9; j++)
    {
        printf("nums[%d]=%d\n", j, nums[j])
        //      nums[0]=100   
        //      nums[1]=110  
    }

}